#include "WaterExhibit.h"
#include "SnowExhibit.h"
#include "WaterSurfaceGrid.h"
#include "SpringPool.h"
#include "ReplayEffects.h"
#include "StormStudy.h"
#include "RainPuddleStudy.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialParameterCollection.h"
#include "Materials/MaterialParameterCollectionInstance.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
#include "TimerManager.h"

namespace
{
const FVector SeaCenter(0, 220000, 1000);
constexpr float LavaStart = -222.f, LavaLength = 292.f;
float LavaWidth(float V, float Bank)
{
    const float Envelope = FMath::Sqrt(FMath::Max(.0001f, 4.f * V * (1.f - V)));
    const float Lobe = FMath::Exp(-FMath::Square((V - (.79f + .055f * Bank)) / .14f));
    return Envelope * (46.f + 19.f * Lobe + 6.f * FMath::Sin(15.f * V + Bank) +
                       3.f * FMath::Cos(31.f * V - 2.f * Bank));
}
float LavaCenterX(float V)
{
    return 21.f * FMath::Sin(2.f * PI * (V - .1f)) - 11.f * FMath::Sin(11.f * V);
}
FVector LavaSurface(float U, float V)
{
    const float S = 2.f * U - 1.f;
    const float Crown = FMath::Sqrt(FMath::Max(0.f, 1.f - S * S));
    const float Ends = FMath::SmoothStep(0.f, .065f, V) * (1.f - FMath::SmoothStep(.94f, 1.f, V));
    const float Fold = .5f + .5f * FMath::Cos(68.f * V + 5.f * S * S + 1.8f * FMath::Sin(11.f * V + S));
    const float Shoulder = FMath::Exp(-FMath::Square((S - .55f * FMath::Sin(9.f * V)) / .51f));
    const float Height = Ends * Crown * (6.f + 13.f * (1.f - V) + 7.f * Shoulder + 2.5f * Fold);
    return FVector(LavaCenterX(V) + S * LavaWidth(V, FMath::Sign(S)), LavaStart + LavaLength * V, .35f + Height);
}
} // namespace

AWaterExhibit::AWaterExhibit()
{
    PrimaryActorTick.bCanEverTick = true;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Origin")));
    Sea = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Ocean"));
    Fall = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Waterfall"));
    Lava = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Lava flow"));
    LavaGlow = CreateDefaultSubobject<UPointLightComponent>(TEXT("Molten glow"));
    LavaGlow->SetupAttachment(RootComponent);
    LavaGlow->SetRelativeLocation(FVector(0, -120, 31));
    LavaGlow->SetLightColor(FLinearColor(1.f, .115f, .015f));
    LavaGlow->SetIntensityUnits(ELightUnits::Lumens);
    LavaGlow->SetIntensity(38.f);
    LavaGlow->SetAttenuationRadius(124.f);
    LavaGlow->SetSourceRadius(21.f);
    LavaGlow->SetCastShadows(false);
    for (auto* Mesh : {Sea.Get(), Fall.Get(), Lava.Get()})
        Mesh->SetupAttachment(RootComponent);
    Sea->SetRelativeLocation(SeaCenter);
    Steam = CreateDefaultSubobject<UNiagaraComponent>(TEXT("Contact steam"));
    Spray = CreateDefaultSubobject<UNiagaraComponent>(TEXT("Impact spray"));
    Smoke = CreateDefaultSubobject<UNiagaraComponent>(TEXT("Smoke comparison"));
    for (auto* FX : {Steam.Get(), Spray.Get(), Smoke.Get()})
        FX->SetupAttachment(RootComponent);
    Steam->SetAutoActivate(false);
    Spray->SetAutoActivate(false);
    Smoke->SetRelativeLocation(FVector(90, 160, 20));
}

void AWaterExhibit::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    RebuildSurfaces();
}

void AWaterExhibit::RebuildSurfaces()
{
    // Dense at the observation point, progressively wider quads out to the horizon.
    BuildWaterGrid(
        Sea, 144, 144, [](float U, float V) { return FVector(OceanGridAxis(U), OceanGridAxis(V), 0); }, SeaMaterial);
    BuildWaterGrid(
        Fall, 24, 48,
        [](float U, float V)
        {
            float Width = 42.f - 12.f * V + 7.f * V * V;
            float Span = (U * 2 - 1) * Width;
            return FVector(-105.f * (1 - V) * (1 - V) + 3.f * FMath::Cos(U * 15) * V, Span,
                           8.f + 215.f * (1 - V * V));
        },
        FallMaterial);
    BuildWaterGrid(Lava, 52, 156, LavaSurface, LavaMaterial);
    Steam->SetAsset(SteamSystem);
    Spray->SetAsset(SpraySystem);
    Smoke->SetAsset(SmokeSystem);
    Steam->SetRelativeLocation(FVector(0, 0, 8));
    Spray->SetRelativeLocation(FVector(0, 0, 8));
}

void AWaterExhibit::BeginPlay()
{
    Super::BeginPlay();
    // These two sources are culled explicitly by view and contact. During a
    // camera cut the previous view can still be used for Niagara distance culling.
    Steam->SetAllowScalability(false);
    Spray->SetAllowScalability(false);
    Molten = Lava->CreateDynamicMaterialInstance(0);
    StudyCamera = GetWorld()->SpawnActor<ACameraActor>();
    Puddles = GetWorld()->SpawnActor<ARainPuddleStudy>(GetActorLocation(), FRotator::ZeroRotator);
    GetWorldTimerManager().SetTimerForNextTick(this, &AWaterExhibit::ContactView);
    EnableInput(GetWorld()->GetFirstPlayerController());
    if (!InputComponent)
        return;
    InputComponent->BindKey(EKeys::One, IE_Pressed, this, &AWaterExhibit::StudioView);
    InputComponent->BindKey(EKeys::Two, IE_Pressed, this, &AWaterExhibit::ContactView);
    InputComponent->BindKey(EKeys::Three, IE_Pressed, this, &AWaterExhibit::SeaView);
    InputComponent->BindKey(EKeys::Four, IE_Pressed, this, &AWaterExhibit::PoolView);
    InputComponent->BindKey(EKeys::Five, IE_Pressed, this, &AWaterExhibit::FireworkView);
    InputComponent->BindKey(EKeys::Six, IE_Pressed, this, &AWaterExhibit::OilView);
    InputComponent->BindKey(EKeys::Seven, IE_Pressed, this, &AWaterExhibit::StormView);
    InputComponent->BindKey(EKeys::Eight, IE_Pressed, this, &AWaterExhibit::PuddleView);
    InputComponent->BindKey(EKeys::Nine, IE_Pressed, this, &AWaterExhibit::SnowfieldView);
    InputComponent->BindKey(EKeys::Zero, IE_Pressed, this, &AWaterExhibit::SnowstormView);
    InputComponent->BindKey(EKeys::SpaceBar, IE_Pressed, this, &AWaterExhibit::ReplayStudy);
    InputComponent->BindKey(EKeys::J, IE_Pressed, this, &AWaterExhibit::ToggleWater);
    InputComponent->BindKey(EKeys::K, IE_Pressed, this, &AWaterExhibit::ToggleLava);
    InputComponent->BindKey(EKeys::D, IE_Pressed, this, &AWaterExhibit::DivertWater);
    InputComponent->BindKey(EKeys::R, IE_Pressed, this, &AWaterExhibit::ToggleBow);
    InputComponent->BindKey(EKeys::C, IE_Pressed, this, &AWaterExhibit::TogglePuddleAngle);
    InputComponent->BindKey(EKeys::P, IE_Pressed, this, &AWaterExhibit::TogglePuddleMotion);
}

void AWaterExhibit::StudioView()
{
    ChooseView(1);
}
void AWaterExhibit::ContactView()
{
    ChooseView(2);
}
void AWaterExhibit::SeaView()
{
    ChooseView(3);
}
void AWaterExhibit::PoolView()
{
    ChooseView(4);
}
void AWaterExhibit::FireworkView(){if(ReplayStudies) ChooseView(5);}
void AWaterExhibit::OilView(){if(ReplayStudies) ChooseView(6);}
void AWaterExhibit::StormView()
{
    if (Storm) ChooseView(7);
}
void AWaterExhibit::PuddleView()
{
    if (Puddles)
        ChooseView(8);
}
void AWaterExhibit::ReplayStudy()
{
    if(ReplayStudies && (View==5 || View==6)) ReplayStudies->Replay();
    if (View == 7 && Storm) Storm->Strike();
    if (View == 8 && Puddles) Puddles->Footstep();
}
void AWaterExhibit::SnowfieldView()
{
    ChooseView(9);
}

void AWaterExhibit::SnowstormView()
{
    ChooseView(0);
}

void AWaterExhibit::ChooseView(int32 Index)
{
    const bool bSnowView = Index == 9 || Index == 0;
    if (bSnowView && !Snow)
        Snow = GetWorld()->SpawnActor<ASnowExhibit>(FVector(0, 0, 55000), FRotator::ZeroRotator);
    View = Index;
    Orbit = 0;
    PositionCamera();
    if (!bSnowView)
    {
        if (auto* PC = GetWorld()->GetFirstPlayerController())
            PC->SetViewTarget(View == 1 && OriginalCamera ? OriginalCamera.Get() : StudyCamera.Get());
    }
    if (Pool)
        Pool->SetRunning(View == 4);
    if (ReplayStudies)
        ReplayStudies->SelectStudy(View == 5, View == 6);
    if (Storm)
        Storm->SetRunning(View == 7);
    if (Puddles)
        Puddles->SetRunning(View == 8);
    if (Snow)
        Snow->SetView(bSnowView, View == 0);
    Sea->SetVisibility(View == 3);
    Smoke->SetVisibility(View == 2);
    UpdateSources();
}

void AWaterExhibit::PositionCamera()
{
    if (!StudyCamera || View == 1)
        return;
    FVector Pivot, Offset;
    float Fov = 55.f;
    if (View == 2)
    {
        Pivot = GetActorLocation() + FVector(-10, 0, 98);
        Offset = FRotator(ContactCameraElevation, -2 + Orbit, 0).Vector() * 640;
    }
    else if (View == 3)
    {
        Pivot = GetActorLocation() + SeaCenter + FVector(-2600, 420, 12);
        Offset = FRotator(4, -8 + Orbit, 0).Vector() * 2650;
        Fov = 71;
    }
    else if (View == 4 && Pool)
    {
        Pivot = Pool->GetActorLocation() + FVector(-15, 10, 55);
        Offset = FRotator(23, -19 + Orbit, 0).Vector() * 520;
    }
    else if (View == 5 && ReplayStudies)
    {
        // Include the launch and the mirrored bloom below the waterline.
        Pivot = ReplayStudies->GetActorLocation() + FVector(0, 0, 60);
        Offset = FRotator(3, Orbit, 0).Vector() * 1220;
        Fov = 68.f;
    }
    else if (View == 6 && ReplayStudies)
    {
        Pivot = ReplayStudies->GetActorLocation();
        Offset = FRotator(44, -12 + Orbit, 0).Vector() * 576;
        Fov = 56.f;
    }
    else if (View == 7 && Storm)
    {
        Pivot = Storm->GetActorLocation() + FVector(85, 25, 74);
        Offset = FRotator(11, Orbit, 0).Vector() * 1270;
        Fov = 66.f;
    }
    else if (View == 8 && Puddles)
    {
        Pivot = Puddles->GetActorLocation() + FVector(0, 0, bPuddleHighAngle ? 10 : 24);
        Offset = FRotator(bPuddleHighAngle ? 53 : 28, -9 + Orbit, 0).Vector() * (bPuddleHighAngle ? 625 : 570);
        Fov = 57.f;
    }
    else
        return;
    StudyCamera->GetCameraComponent()->SetFieldOfView(Fov);
    auto& Post = StudyCamera->GetCameraComponent()->PostProcessSettings;
    Post.bOverride_AutoExposureBias = View == 5 || View == 7;
    Post.AutoExposureBias = View == 5 ? -4.2f : -2.45f;
    StudyCamera->SetActorLocationAndRotation(Pivot + Offset, (-Offset).Rotation());
}

void AWaterExhibit::ToggleWater()
{
    if (View == 8 && Puddles)
    {
        Puddles->ToggleRain();
        return;
    }
    if (View == 4 && Pool)
    {
        Pool->ToggleFlow();
        return;
    }
    if (View == 2)
    {
        bWater = !bWater;
        UpdateSources();
    }
}
void AWaterExhibit::ToggleLava()
{
    if (View == 2)
    {
        bHot = !bHot;
        UpdateSources();
    }
}
void AWaterExhibit::DivertWater()
{
    if (View == 2)
    {
        bDiverted = !bDiverted;
        UpdateSources();
    }
}
void AWaterExhibit::ToggleBow()
{
    if (View == 8 && Puddles)
    {
        Puddles->ToggleRefraction();
        return;
    }
    if (View == 2)
    {
        bBow = !bBow;
        UpdateSources();
    }
}

void AWaterExhibit::TogglePuddleAngle()
{
    if (View == 8 && Puddles)
    {
        bPuddleHighAngle = !bPuddleHighAngle;
        PositionCamera();
    }
}

void AWaterExhibit::TogglePuddleMotion()
{
    if (View == 8 && Puddles)
        Puddles->ToggleMotion();
}

void AWaterExhibit::UpdateSources()
{
    FVector Foot = bDiverted ? FVector(105, 95, 8) : FVector(0, 0, 8);
    Fall->SetVisibility(bWater && View == 2);
    Lava->SetVisibility(bHot && View == 2);
    LavaGlow->SetVisibility(bHot && View == 2);
    Spray->SetVisibility(View == 2);
    Steam->SetVisibility(View == 2);
    const float V = (Foot.Y - LavaStart) / LavaLength;
    bQuenching = false;
    if (bWater && bHot && V >= 0.f && V <= 1.f)
    {
        const float Offset = Foot.X - LavaCenterX(V);
        const float S = Offset / LavaWidth(V, FMath::Sign(Offset));
        bQuenching = FMath::Abs(S) <= 1.f;
        if (bQuenching)
        {
            Foot.Z = LavaSurface(.5f * (S + 1.f), V).Z;
            Steam->SetRelativeLocation(Foot);
        }
    }
    Fall->SetRelativeLocation(FVector(Foot.X, Foot.Y, Foot.Z - 8.f));
    Spray->SetRelativeLocation(Foot);
    auto SetSource = [](UNiagaraComponent* FX, bool On, bool& Emitting)
    {
        if (On == Emitting)
            return;
        Emitting = On;
        if (On)
            FX->Activate(true);
        else
            FX->Deactivate();
    };
    SetSource(Spray, bWater && View == 2, bSpraying);
    SetSource(Steam, bQuenching && View == 2, bSteaming);
    if (SprayParameters)
    {
        auto* Params = GetWorld()->GetParameterCollectionInstance(SprayParameters);
        const FVector SunRay = KeyLight ? KeyLight->GetActorForwardVector() : FRotator(-43, 142, 0).Vector();
        Params->SetVectorParameterValue(TEXT("SunRay"), FLinearColor(SunRay.X, SunRay.Y, SunRay.Z, 0));
        Params->SetScalarParameterValue(TEXT("Bow"), bBow ? 1.f : 0.f);
    }
}

void AWaterExhibit::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    const float Next = FMath::FInterpConstantTo(CooledFraction, bQuenching ? 1.f : 0.f, DeltaSeconds,
                                                bQuenching ? .95f : .24f);
    if (Molten && Next != CooledFraction)
        Molten->SetScalarParameterValue(TEXT("Contact"), Next);
    CooledFraction = Next;
    if (View == 1 || View == 9 || View == 0)
        return;
    if (auto* PC = GetWorld()->GetFirstPlayerController())
    {
        const int32 Direction =
            int32(PC->IsInputKeyDown(EKeys::Right)) - int32(PC->IsInputKeyDown(EKeys::Left));
        if (Direction)
        {
            Orbit += Direction * DeltaSeconds * 30;
            PositionCamera();
        }
    }
}
