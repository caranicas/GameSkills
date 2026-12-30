#include "RainPuddleStudy.h"
#include "ShallowPuddleSurface.h"
#include "EffectCards.h"
#include "Camera/PlayerCameraManager.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/RectLightComponent.h"
#include "GameFramework/PlayerController.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
const FVector RainDirection(.12, -.19, -1);
const FVector2D FootstepPosition(44, -38);
constexpr float RainRate = 205.f;
constexpr float RainTop = 295.f;
}

ARainPuddleStudy::ARainPuddleStudy()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.bStartWithTickEnabled = false;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Stage")));
    Surface = CreateDefaultSubobject<UShallowPuddleSurface>(TEXT("Shallow water"));
    Surface->SetupAttachment(RootComponent);
    Weather = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Rain and contact spray"));
    Weather->SetupAttachment(RootComponent);
    Weather->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Weather->SetCastShadow(false);

    WarmLight = CreateDefaultSubobject<URectLightComponent>(TEXT("Warm reflection"));
    CoolLight = CreateDefaultSubobject<URectLightComponent>(TEXT("Cool reflection"));
    for (URectLightComponent* Light : {WarmLight.Get(), CoolLight.Get()})
    {
        Light->SetupAttachment(RootComponent);
        Light->SetMobility(EComponentMobility::Movable);
        Light->SetAttenuationRadius(575.f);
        Light->SetCastShadows(false);
        Light->SetSourceWidth(103.f);
        Light->SetSourceHeight(48.f);
        Light->SetVisibility(false);
    }
    WarmLight->SetRelativeLocationAndRotation(FVector(-238, -114, 172), FRotator(-35, 24, 0));
    WarmLight->SetLightColor(FLinearColor(1.f, .54f, .25f));
    WarmLight->SetIntensity(3380.f);
    CoolLight->SetRelativeLocationAndRotation(FVector(-249, 135, 179), FRotator(-33, -26, 0));
    CoolLight->SetLightColor(FLinearColor(.29f, .60f, 1.f));
    CoolLight->SetIntensity(3475.f);
    CoolLight->SetSourceWidth(78.f);

    RippleLight = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("Glancing key"));
    RippleLight->SetupAttachment(RootComponent);
    RippleLight->SetMobility(EComponentMobility::Movable);
    RippleLight->SetRelativeRotation(FRotator(-31, -9, 0));
    RippleLight->SetCastShadows(false);
    RippleLight->SetIntensity(.9f);
    RippleLight->SetLightColor(FLinearColor(.77f, .86f, 1.f));
    RippleLight->SetForwardShadingPriority(10);
    RippleLight->SetVisibility(false);

    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Water(TEXT("/Game/EffectsRoom/Puddles/M_ShallowPuddle"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Damp(TEXT("/Game/EffectsRoom/Puddles/M_DampStone"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Rain(TEXT("/Game/EffectsRoom/Puddles/M_PuddleRain"));
    WaterMaterial = Water.Object;
    DampMaterial = Damp.Object;
    RainMaterial = Rain.Object;
}

void ARainPuddleStudy::BeginPlay()
{
    Super::BeginPlay();
    Surface->Build({
        {{12, -29}, {114, 140}, .65f},
        {{-125, 123}, {59, 86}, 2.9f},
        {{136, 154}, {56, 66}, 1.4f},
        {{-89, -186}, {45, 53}, 4.1f},
        {{-40, 184}, {24, 34}, 1.8f}
    }, WaterMaterial, DampMaterial);
    Weather->SetMaterial(0, RainMaterial);
    SetRunning(false);
}

void ARainPuddleStudy::SetRunning(bool bRunning)
{
    SetActorHiddenInGame(!bRunning);
    SetActorTickEnabled(bRunning);
    WarmLight->SetVisibility(bRunning);
    CoolLight->SetVisibility(bRunning);
    RippleLight->SetVisibility(bRunning);
    if (bRunning)
    {
        if (bRain && Drops.IsEmpty())
            for (int32 I = 0; I < 91; ++I)
                SpawnDrop(true);
    }
    else
    {
        Drops.Reset();
        Splashes.Reset();
        Surface->ClearContacts();
        Weather->ClearAllMeshSections();
        BirthCredit = 0.f;
        bMotionPaused = false;
    }
}

void ARainPuddleStudy::ToggleRain()
{
    bRain = !bRain; // Airborne drops finish their flight; existing surface impulses run out on their own.
}

void ARainPuddleStudy::ToggleRefraction()
{
    bRefraction = !bRefraction;
    Surface->SetRefractionEnabled(bRefraction);
}

void ARainPuddleStudy::ToggleMotion()
{
    bMotionPaused = !bMotionPaused;
}

void ARainPuddleStudy::Footstep()
{
    const FVector Point(FootstepPosition.X, FootstepPosition.Y, Surface->GetWaterLevel());
    if (Surface->AddWaterContact(GetActorTransform().TransformPosition(Point), 2.65f, 13.f))
        Splash(Point, 17, 102.f);
}

void ARainPuddleStudy::SpawnDrop(bool bPrefill)
{
    const FVector2D XY(Random.FRandRange(-245, 247), Random.FRandRange(-255, 255));
    const float Ground = Surface->Covers(XY) ? Surface->GetWaterLevel() : 0.f;
    Drops.Add({FVector(XY.X, XY.Y, Ground), bPrefill ? static_cast<float>(Random.FRandRange(0, RainTop)) : RainTop,
               static_cast<float>(Random.FRandRange(570, 860)), static_cast<float>(Random.FRandRange(10, 24)),
               static_cast<float>(Random.FRandRange(.20f, .48f)), static_cast<float>(Random.FRandRange(.30f, .85f))});
}

void ARainPuddleStudy::Splash(FVector Origin, int32 Count, float Speed)
{
    for (int32 I = 0; I < Count; ++I)
    {
        const float Angle = Random.FRandRange(0, 2 * PI);
        const float Lateral = Random.FRandRange(.3f, .65f) * Speed;
        const FVector Velocity(FMath::Cos(Angle) * Lateral, FMath::Sin(Angle) * Lateral,
                               Random.FRandRange(.55f, 1.f) * Speed);
        Splashes.Add({Origin, Velocity, 0.f, static_cast<float>(Velocity.Z / 340.f)});
    }
}

void ARainPuddleStudy::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!bMotionPaused)
    {
        if (bRain)
        {
            BirthCredit += DeltaSeconds * RainRate;
            while (BirthCredit >= 1.f)
            {
                SpawnDrop(false);
                BirthCredit -= 1.f;
            }
        }
        for (FSplash& Drop : Splashes)
            Drop.Age += DeltaSeconds;
        Splashes.RemoveAllSwap([](const FSplash& Drop) { return Drop.Age >= Drop.Life; }, EAllowShrinking::No);
        for (FDrop& Drop : Drops)
        {
            Drop.Height -= DeltaSeconds * Drop.Speed;
            if (Drop.Height > 0.f)
                continue;
            const FVector WorldContact = GetActorTransform().TransformPosition(Drop.Landing);
            if (Surface->AddWaterContact(WorldContact, Drop.Opacity, 2.5f) && Drop.Opacity > .56f)
                Splash(Drop.Landing, 3, 66.f);
        }
        Drops.RemoveAllSwap([](const FDrop& Drop) { return Drop.Height <= 0.f; }, EAllowShrinking::No);
        Surface->Advance(DeltaSeconds);
    }
    DrawWeather();
}

void ARainPuddleStudy::DrawWeather() const
{
    const auto* PC = GetWorld()->GetFirstPlayerController();
    if (!PC || !PC->PlayerCameraManager)
        return;
    const FVector Eye = GetActorTransform().InverseTransformPosition(PC->PlayerCameraManager->GetCameraLocation());
    FEffectCards Cards;
    for (const FDrop& Drop : Drops)
    {
        const FVector Tip = Drop.Landing - RainDirection * Drop.Height;
        const FVector Across = FVector::CrossProduct(RainDirection, Eye - Tip).GetSafeNormal();
        Cards.Strip(Tip - RainDirection * Drop.Length, Tip, Across, Drop.Width * .42f, Drop.Width,
                    FLinearColor(Drop.Opacity, .32f, 0, 1));
    }
    for (const FSplash& Drop : Splashes)
    {
        const FVector A = Drop.Origin + Drop.Launch * Drop.Age - FVector(0, 0, 340.f * FMath::Square(Drop.Age));
        const FVector Direction = (Drop.Launch - FVector(0, 0, 680.f * Drop.Age)).GetSafeNormal();
        const FVector Across = FVector::CrossProduct(Direction, Eye - A).GetSafeNormal();
        const float Fade = 1.f - Drop.Age / Drop.Life;
        Cards.Strip(A - Direction * 1.7f, A, Across, .17f, .32f, FLinearColor(Fade, .65f, 0, 1));
    }
    Cards.Draw(Weather);
}
