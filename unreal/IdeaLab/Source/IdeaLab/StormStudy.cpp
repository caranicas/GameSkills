#include "StormStudy.h"
#include "EffectCards.h"
#include "Camera/PlayerCameraManager.h"
#include "Components/AudioComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Sound/SoundWave.h"
#include "UObject/ConstructorHelpers.h"

AStormStudy::AStormStudy()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.bStartWithTickEnabled = false;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Storm origin")));
    Sky = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Storm ceiling"));
    Sea = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Storm sea"));
    Weather = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Rain and lightning"));
    for (UPrimitiveComponent* Mesh : TArray<UPrimitiveComponent*>{Sky, Sea, Weather})
    {
        Mesh->SetupAttachment(RootComponent);
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->SetCastShadow(false);
        Mesh->SetVisibility(false);
    }
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));

    Sky->SetStaticMesh(Sphere.Object);
    Sky->SetRelativeScale3D(FVector(1800));


    FlashLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("Lightning spill"));
    FlashLight->SetupAttachment(RootComponent);
    FlashLight->SetLightColor(FLinearColor(.66f, .79f, 1.f));
    FlashLight->SetAttenuationRadius(1600);
    FlashLight->SetCastShadows(false);
    FlashLight->SetIntensity(0);
    RainAudio = CreateDefaultSubobject<UAudioComponent>(TEXT("Wind and rain"));
    ThunderAudio = CreateDefaultSubobject<UAudioComponent>(TEXT("Thunder roll"));
    for (UAudioComponent* Audio : {RainAudio.Get(), ThunderAudio.Get()})
    {
        Audio->SetupAttachment(RootComponent);
        Audio->bAutoActivate = false;
        Audio->bAllowSpatialization = false;
    }
}

void AStormStudy::BeginPlay()
{
    Super::BeginPlay();
    Clouds = Sky->CreateDynamicMaterialInstance(0, CloudMaterial);
    BuildSea();
    SeaSurface = Sea->CreateDynamicMaterialInstance(0, SeaMaterial);
    Weather->SetMaterial(0, StreakMaterial);
    RainAudio->SetSound(RainLoop);
    ThunderAudio->SetSound(Thunder);
    FRandomStream RainSeed(1153);
    for (int32 I = 0; I < 1900; ++I)
    {
        const FVector P(RainSeed.FRandRange(-1150, 1150), RainSeed.FRandRange(-1150, 1150),
                        RainSeed.FRandRange(0, 800));
        Drops.Add({P, float(RainSeed.FRandRange(650, 890)), float(RainSeed.FRandRange(8, 24)),
                   float(RainSeed.FRandRange(.20f, .55f)), float(RainSeed.FRandRange(.15f, .52f))});
    }
    SetRunning(false);
}

void AStormStudy::SetRunning(bool Enabled)
{
    bRunning = Enabled;
    Time = 0;
    LastStrike = -10;
    NextStrike = 1.8f;
    bThunderPending = false;
    Channel.Reset();
    Weather->ClearAllMeshSections();
    FlashLight->SetIntensity(0);
    for (auto* Material : {Clouds.Get(), SeaSurface.Get()})
        if (Material) Material->SetScalarParameterValue(TEXT("Flash"), 0);
    SetActorHiddenInGame(!Enabled);
    RootComponent->SetVisibility(Enabled, true);
    SetActorTickEnabled(Enabled);
    ResetWreckage(Enabled);
    ThunderAudio->Stop();
    if (Enabled) RainAudio->Play();
    else RainAudio->Stop();
}

void AStormStudy::TraceBranch(FVector A, FVector B, float Width, float Start, float End, int32 Depth, float Strength)
{
    if (Depth == 0)
    {
        Channel.Add({A, B, Width, Start, Strength});
        return;
    }
    const float Span = FVector::Distance(A, B) * (Depth < 3 ? .49f : .27f);
    const FVector Mid = (A + B) * .5 + FVector(Random.FRandRange(-Span, Span), Random.FRandRange(-Span, Span),
                                                Random.FRandRange(-Span * .28f, Span * .28f));
    const float Half = (Start + End) * .5f;
    TraceBranch(A, Mid, Width, Start, Half, Depth - 1, Strength);
    TraceBranch(Mid, B, Width * .97f, Half, End, Depth - 1, Strength);
}

void AStormStudy::Strike()
{
    if (!bRunning || Time - LastStrike < 1.f) return;
    LastStrike = Time;
    NextStrike = Time + Random.FRandRange(6.f, 9.f);
    bThunderPending = true;
    Channel.Reset();
    FVector Foot(-220, Random.FRandRange(-255, 255), 0);
    Foot.Z = SeaHeight(Foot);
    const FVector Crown = Foot + FVector(-50, Random.FRandRange(-140, 140), Random.FRandRange(466, 512));
    TraceBranch(Crown, Foot, 1.62f, 0, .050f, 6, 1);
    const int32 TrunkCount = Channel.Num();
    for (int32 I = 0; I < 7; ++I)
    {
        const FSegment Parent = Channel[Random.RandRange(2, TrunkCount - 8)];
        const float Reach = Random.FRandRange(45, 136) * (I % 2 ? -1 : 1);
        const FVector Tip = Parent.A + FVector(Random.FRandRange(-70, 70), Reach, -Random.FRandRange(30, 102));
        TraceBranch(Parent.A, Tip, 1.05f, Parent.Start, Parent.Start + .034f, 3, .64f);
    }
    FlashLight->SetRelativeLocation(Foot + FVector(0, 0, 120));
    for (auto* Material : {Clouds.Get(), SeaSurface.Get()})
        if (Material) Material->SetVectorParameterValue(TEXT("StrikeWorld"), FLinearColor(GetActorLocation() + Crown));
    UE_LOG(LogTemp, Verbose, TEXT("Storm strike at %.3f"), Time);
}

void AStormStudy::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    Time += DeltaSeconds;
    AdvanceSea();
    if (Time >= NextStrike) Strike();
    const float Age = Time - LastStrike;
    if (bThunderPending && Age >= .60f)
    {
        ThunderAudio->Play();
        bThunderPending = false;
    }
    const float Pulse = .11f * FMath::Exp(-18 * Age) +
        (Age >= .05f ? FMath::Exp(-12 * (Age - .05f)) : 0.f);
    const float CloudFlash = .85f * Pulse + .25f * FMath::Exp(-3.8f * Age);
    for (auto* Material : {Clouds.Get(), SeaSurface.Get()})
    {
        if (!Material) continue;
        Material->SetScalarParameterValue(TEXT("Flash"), CloudFlash);
        Material->SetScalarParameterValue(TEXT("StormTime"), Time);
    }
    FlashLight->SetIntensity(Pulse * 95000.f);
    const auto* PC = GetWorld()->GetFirstPlayerController();
    if (!PC || !PC->PlayerCameraManager) return;
    const FVector Eye = GetActorTransform().InverseTransformPosition(PC->PlayerCameraManager->GetCameraLocation());
    FEffectCards Cards;
    DrawSpindrift(Cards, Eye);
    const FVector Fall = FVector(.045, .24, -1).GetSafeNormal();
    for (const FDrop& D : Drops)
    {
        const float Travel = Time * D.Speed;
        const float Z = 800 - FMath::Fmod(800 - D.Start.Z + Travel, 800.f);
        const float Y = FMath::Fmod(D.Start.Y + 1150 + Travel * .24f, 2300.f) - 1150;
        const float X = FMath::Fmod(D.Start.X + 1150 + Travel * .045f, 2300.f) - 1150;
        const FVector B(X, Y, Z);
        const FVector Side = FVector::CrossProduct(Fall, Eye - B).GetSafeNormal();
        Cards.Strip(B - Fall * D.Length, B, Side, D.Width * .6f, D.Width,
                    FLinearColor(0, .23f + .68f * Pulse, D.Opacity, 1));
    }
    if (Age < .48f)
    {
        for (const FSegment& S : Channel)
        {
            if (Age < S.Start) continue;
            const FVector Side = FVector::CrossProduct(S.B - S.A, Eye - S.A).GetSafeNormal();
            Cards.Strip(S.A, S.B, Side, S.Width * 3.2f, S.Width * 3.2f,
                        FLinearColor(1, FMath::Min(1.f, Pulse) * S.Strength, 1, 1));
        }
    }
    Cards.Draw(Weather);
}
