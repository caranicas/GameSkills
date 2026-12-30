#include "SnowExhibit.h"

#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/GameViewportClient.h"
#include "GameFramework/PlayerController.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "ProceduralMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
constexpr int32 Columns = 181;
constexpr int32 Rows = 137;
constexpr float Step = 6.5f;
constexpr float HalfX = (Columns - 1) * Step / 2;
constexpr float HalfY = (Rows - 1) * Step / 2;
constexpr float Radius = 34.f;
const FVector2D BranchBase(225, 150);
const FVector2D BallStart(-335, -95);

struct FWeather
{
    FVector Sun;
    FLinearColor Light;
    FLinearColor Sky;
    FLinearColor Horizon;
    FLinearColor Zenith;
    float Haze;
    float Wind;
    float Flakes;
    float Halo;
    float DiscSize;
};

const FWeather Presets[] = {{{0.84f, -0.50f, 0.25f},
                             {1.47f, .91f, .52f},
                             {.21f, .31f, .55f},
                             {.66f, .49f, .38f},
                             {.085f, .24f, .51f},
                             .00008f,
                             .16f,
                             .22f,
                             .01f,
                             .009f},
                            {{0.37f, -0.18f, 0.91f},
                             {1.30f, 1.20f, 1.06f},
                             {.33f, .43f, .63f},
                             {.57f, .70f, .78f},
                             {.06f, .25f, .62f},
                             .00006f,
                             .25f,
                             .16f,
                             0,
                             .008f},
                            {{0.86f, 0.36f, 0.35f},
                             {.15f, .24f, .43f},
                             {.046f, .076f, .16f},
                             {.080f, .145f, .25f},
                             {.009f, .021f, .069f},
                             .00009f,
                             .31f,
                             .31f,
                             .04f,
                             .016f},
                            {{0.96f, 0.00f, 0.28f},
                             {.14f, .18f, .23f},
                             {.62f, .68f, .75f},
                             {.65f, .72f, .79f},
                             {.48f, .57f, .68f},
                             .0015f,
                             .96f,
                             1.f,
                             0,
                             .008f},
                            {{0.95f, 0.02f, 0.30f},
                             {1.18f, 1.00f, .79f},
                             {.30f, .40f, .60f},
                             {.50f, .59f, .69f},
                             {.08f, .25f, .51f},
                             .00011f,
                             .42f,
                             .40f,
                             .20f,
                             .009f}};

float DriftAt(float X, float Y)
{
    const float Ridge = X * .011f + Y * .017f + 1.05f * FMath::Sin(Y * .010f);
    const float Bank = FMath::Exp(-FMath::Square((X - 365.f) / 180.f) - FMath::Square((Y + 180.f) / 190.f));
    const FVector2D Position(X, Y);
    const float EdgeFade = 1 - FMath::SmoothStep(260., 435., Position.Size());
    return (5 + 12 * FMath::Sin(Ridge) + 6 * FMath::Sin(Y * .019f - X * .006f) + 44 * Bank +
            2 * FMath::PerlinNoise2D(Position * .018f)) * EdgeFade;
}

void AddQuad(TArray<int32>& Triangles, int32 First)
{
    Triangles.Append({First, First + 1, First + 2, First, First + 2, First + 3});
}
} // namespace

ASnowExhibit::ASnowExhibit()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.bStartWithTickEnabled = false;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("SnowStage"));
    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("SnowCamera"));
    Camera->SetupAttachment(RootComponent);
    Camera->SetFieldOfView(62);
    auto& Post = Camera->PostProcessSettings;
    Post.bOverride_AutoExposureMethod = true;
    Post.AutoExposureMethod = AEM_Manual;
    Post.bOverride_AutoExposureApplyPhysicalCameraExposure = true;
    Post.AutoExposureApplyPhysicalCameraExposure = false;
    Post.bOverride_AutoExposureBias = true;
    Post.AutoExposureBias = -.28f;
    Post.bOverride_LocalExposureHighlightContrastScale = true;
    Post.LocalExposureHighlightContrastScale = 1;
    Post.bOverride_LocalExposureShadowContrastScale = true;
    Post.LocalExposureShadowContrastScale = 1;
    Post.bOverride_MotionBlurAmount = true;
    Post.MotionBlurAmount = 0;
    Post.bOverride_VignetteIntensity = true;
    Post.VignetteIntensity = .24f;

    Terrain = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("SnowSurface"));
    Air = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("WindAndPowder"));
    for (auto* Mesh : {Terrain.Get(), Air.Get()})
    {
        Mesh->SetupAttachment(RootComponent);
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->SetCastShadow(false);
    }
    Sky = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WinterSky"));
    Sky->SetupAttachment(RootComponent);
    Sky->SetRelativeScale3D(FVector(290));
    Sky->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Sky->SetCastShadow(false);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    Sky->SetStaticMesh(Sphere.Object);
    Ball = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RollingBall"));
    BallCap = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BallSnow"));
    for (auto* Mesh : {Ball.Get(), BallCap.Get()})
    {
        Mesh->SetupAttachment(RootComponent);
        Mesh->SetStaticMesh(Sphere.Object);
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->SetCastShadow(false);
    }
    Ball->SetRelativeScale3D(FVector(Radius / 50.f));

    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Surface(
        TEXT("/Game/EffectsRoom/Snow/M_SnowSurface.M_SnowSurface"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Atmosphere(
        TEXT("/Game/EffectsRoom/Snow/M_SnowSky.M_SnowSky"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Particles(
        TEXT("/Game/EffectsRoom/Snow/M_SnowAir.M_SnowAir"));
    Terrain->SetMaterial(0, Surface.Object);
    Terrain->SetMaterial(1, Surface.Object);
    Ball->SetMaterial(0, Surface.Object);
    BallCap->SetMaterial(0, Surface.Object);
    Sky->SetMaterial(0, Atmosphere.Object);
    Air->SetMaterial(0, Particles.Object);
}

void ASnowExhibit::BeginPlay()
{
    Super::BeginPlay();
    SetActorHiddenInGame(true);
}

void ASnowExhibit::SetView(bool bEnabled, bool bWeatherView)
{
    if (!bEnabled && !bActive)
        return;
    const bool bWasActive = bActive;
    bActive = bEnabled;
    if (bActive && Cells.IsEmpty())
    {
        TerrainMaterial = Terrain->CreateDynamicMaterialInstance(0);
        Terrain->SetMaterial(1, TerrainMaterial);
        BallMaterial = Ball->CreateDynamicMaterialInstance(0);
        CapMaterial = BallCap->CreateDynamicMaterialInstance(0);
        WoodMaterial = UMaterialInstanceDynamic::Create(TerrainMaterial->Parent, this);
        SkyMaterial = Sky->CreateDynamicMaterialInstance(0);
        BallMaterial->SetVectorParameterValue(TEXT("Tint"), FLinearColor(.23f, .44f, .54f, 1));
        CapMaterial->SetVectorParameterValue(TEXT("Tint"), FLinearColor(.84f, .91f, .97f, 1));
        WoodMaterial->SetVectorParameterValue(TEXT("Tint"), FLinearColor(.14f, .086f, .064f, 1));
        BallPosition = BallStart;
        BuildTerrain();
        BuildProps();
    }
    SetActorHiddenInGame(!bActive);
    SetActorTickEnabled(bActive);
    if (bActive)
    {
        if (bWeather != bWeatherView)
        {
            bWeather = bWeatherView;
            Orbit = 0;
            SetPreset(bWeather ? 4 : 0);
        }
        UpdateCamera(0);
        if (auto* PC = GetWorld()->GetFirstPlayerController())
        {
            if (!bWasActive)
            {
                bPreviousCursor = PC->bShowMouseCursor;
                if (const auto* Viewport = GetWorld()->GetGameViewport())
                    PreviousCaptureMode = Viewport->GetMouseCaptureMode();
            }
            if (auto* Viewport = GetWorld()->GetGameViewport())
                Viewport->SetMouseCaptureMode(bWeather ? PreviousCaptureMode
                                                       : EMouseCaptureMode::CaptureDuringMouseDown);
            PC->bShowMouseCursor = !bWeather;
            PC->SetViewTarget(this);
        }
    }
    else
    {
        bDragging = false;
        if (auto* PC = GetWorld()->GetFirstPlayerController())
            PC->bShowMouseCursor = bPreviousCursor;
        if (auto* Viewport = GetWorld()->GetGameViewport())
            Viewport->SetMouseCaptureMode(PreviousCaptureMode);
    }
}

void ASnowExhibit::BuildTerrain()
{
    Cells.SetNum(Columns * Rows);
    Vertices.SetNum(Cells.Num());
    Normals.Init(FVector::UpVector, Cells.Num());
    Colors.Init(FLinearColor(0, 0, 0, 1), Cells.Num());
    TArray<int32> Indices;
    for (int32 Y = 0; Y < Rows; ++Y)
    {
        for (int32 X = 0; X < Columns; ++X)
        {
            const int32 I = Y * Columns + X;
            const FVector2D P(X * Step - HalfX, Y * Step - HalfY);
            Cells[I].Drift = DriftAt(P.X, P.Y);
            Vertices[I] = FVector(P, Cells[I].Drift);
            if (X + 1 < Columns && Y + 1 < Rows)
                Indices.Append({I, I + Columns, I + 1, I + 1, I + Columns, I + Columns + 1});
        }
    }
    Terrain->CreateMeshSection_LinearColor(0, Vertices, Indices, Normals, {}, Colors, {}, false, false);

    // The neutral plate flows into a coarse apron. Its inner ring exactly follows the plate perimeter.
    TArray<FVector> Apron;
    TArray<int32> ApronIndices;
    const TArray<FVector2D> Corners = {{HalfX, HalfY}, {-HalfX, HalfY}, {-HalfX, -HalfY}, {HalfX, -HalfY}};
    constexpr int32 Segments = 80;
    constexpr int32 RingSize = 4 * Segments;
    const float Rings[] = {0, 40, 170, 430, 900, 1750, 3600, 6900, 10500};
    for (int32 R = 0; R < UE_ARRAY_COUNT(Rings); ++R)
    {
        for (int32 S = 0; S < RingSize; ++S)
        {
            const FVector2D Edge =
                FMath::Lerp(Corners[S / Segments], Corners[(S / Segments + 1) % 4], float(S % Segments) / Segments);
            const FVector2D P = Edge + Edge.GetSafeNormal() * Rings[R];
            const float Dune = (74 * FMath::Sin(P.X * .0026 + P.Y * .005f) - Rings[R] * .018f) *
                               FMath::SmoothStep(70.f, 1400.f, Rings[R]);
            Apron.Add(FVector(P, Dune));
            if (R)
            {
                const int32 Inner = (R - 1) * RingSize + S;
                const int32 Next = (R - 1) * RingSize + (S + 1) % RingSize;
                ApronIndices.Append({Inner, Next, Inner + RingSize, Next, Next + RingSize, Inner + RingSize});
            }
        }
    }
    TArray<FVector> ApronNormals;
    ApronNormals.Init(FVector::ZeroVector, Apron.Num());
    for (int32 T = 0; T < ApronIndices.Num(); T += 3)
    {
        const int32 A = ApronIndices[T], B = ApronIndices[T + 1], C = ApronIndices[T + 2];
        const FVector Normal = FVector::CrossProduct(Apron[B] - Apron[A], Apron[C] - Apron[A]);
        const FVector Up = Normal.Z < 0 ? -Normal : Normal;
        ApronNormals[A] += Up;
        ApronNormals[B] += Up;
        ApronNormals[C] += Up;
    }
    for (FVector& Normal : ApronNormals)
        Normal.Normalize();
    TArray<FLinearColor> ApronColors;
    ApronColors.Init(FLinearColor(0, 0, 0, 1), Apron.Num());
    Terrain->CreateMeshSection_LinearColor(1, Apron, ApronIndices, ApronNormals, {}, ApronColors, {}, false, false);
    UpdateSurface(0);
}

void ASnowExhibit::BuildProps()
{
    UStaticMesh* Sphere = Ball->GetStaticMesh();
    auto Make = [&](FVector Position, FRotator Rotation, FVector Size,
                    UMaterialInterface* Material) -> UStaticMeshComponent*
    {
        auto* Shape = NewObject<UStaticMeshComponent>(this);
        Shape->SetupAttachment(RootComponent);
        Shape->SetStaticMesh(Sphere);
        Shape->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Shape->SetCastShadow(false);
        Shape->SetMaterial(0, Material);
        Shape->SetRelativeLocationAndRotation(Position, Rotation);
        Shape->SetRelativeScale3D(Size / 100);
        Shape->RegisterComponent();
        return Shape;
    };
    const FVector Root(BranchBase, HeightAt(BranchBase) - 7);
    auto Bough = [&](FVector A, FVector B, float Width, bool bCollects)
    {
        A += Root;
        B += Root;
        const FVector Axis = B - A;
        const FRotator Rotation = Axis.Rotation();
        const FVector Middle = (A + B) * .5;
        Make(Middle, Rotation, FVector(Axis.Size() + Width, Width, Width), WoodMaterial);
        if (bCollects)
        {
            const FVector LoadCenter = Middle + FVector(0, 0, Width * .38f);
            const FVector LoadSize(Axis.Size() + Width * .45f, Width * 1.8f, Width * 1.22f);
            CapPositions.Add(LoadCenter);
            CapSizes.Add(LoadSize);
            BoughCaps.Add(Make(LoadCenter, Rotation, LoadSize, CapMaterial));
        }
    };
    Bough({0, 0, 0}, {-9, 1, 240}, 20, false);
    Bough({-5, 0, 87}, {-57, -91, 119}, 17, true);
    Bough({-4, 0, 100}, {15, 105, 141}, 17, true);
    Bough({-7, 0, 145}, {-54, 83, 185}, 13, true);
    Bough({-7, 0, 155}, {13, -74, 187}, 14, true);
    Bough({-8, 0, 193}, {-33, 52, 224}, 10, true);
    Bough({-40, -65, 109}, {-94, -105, 139}, 9, true);
    Bough({7, 72, 127}, {52, 104, 157}, 9, true);
    Bough({-48, 70, 176}, {-71, 97, 202}, 7, true);
}

float ASnowExhibit::CellHeight(int32 Index) const
{
    const FCell& Cell = Cells[Index];
    return (Has(ELayer::Drifts) ? Cell.Drift : 0.f) + (Has(ELayer::Tracks) ? Cell.Cut + Cell.Rim : 0.f);
}

float ASnowExhibit::HeightAt(FVector2D Position) const
{
    const double X = FMath::Clamp((Position.X + HalfX) / Step, 0., Columns - 1.001f);
    const double Y = FMath::Clamp((Position.Y + HalfY) / Step, 0., Rows - 1.001f);
    const int32 IX = FMath::FloorToInt(X), IY = FMath::FloorToInt(Y);
    const int32 I = IY * Columns + IX;
    return FMath::BiLerp(CellHeight(I), CellHeight(I + 1), CellHeight(I + Columns), CellHeight(I + Columns + 1),
                         float(X - IX), float(Y - IY));
}

void ASnowExhibit::Stamp(FVector2D Center, FVector2D Forward, FVector2D Radii, float Strength)
{
    if (!Has(ELayer::Tracks))
        return;
    const FVector2D Side(-Forward.Y, Forward.X);
    const float Reach = 1.55f * FMath::Max(Radii.X, Radii.Y);
    const int32 MinX = FMath::Clamp(FMath::FloorToInt((Center.X + HalfX - Reach) / Step), 1, Columns - 2);
    const int32 MaxX = FMath::Clamp(FMath::CeilToInt((Center.X + HalfX + Reach) / Step), 1, Columns - 2);
    const int32 MinY = FMath::Clamp(FMath::FloorToInt((Center.Y + HalfY - Reach) / Step), 1, Rows - 2);
    const int32 MaxY = FMath::Clamp(FMath::CeilToInt((Center.Y + HalfY + Reach) / Step), 1, Rows - 2);
    for (int32 Y = MinY; Y <= MaxY; ++Y)
    {
        for (int32 X = MinX; X <= MaxX; ++X)
        {
            const FVector2D Delta = FVector2D(X * Step - HalfX, Y * Step - HalfY) - Center;
            const FVector2D Shoe(FVector2D::DotProduct(Delta, Forward) / Radii.X,
                                 FVector2D::DotProduct(Delta, Side) / Radii.Y);
            const float Distance = Shoe.Size();
            FCell& Cell = Cells[Y * Columns + X];
            const float Press = 1 - FMath::SmoothStep(.32f, 1.f, Distance);
            const float Edge =
                FMath::SmoothStep(.66f, 1.04f, Distance) * (1 - FMath::SmoothStep(1.06f, 1.50f, Distance));
            Cell.Cut = FMath::Min(Cell.Cut, -Strength * Press);
            Cell.Packed = FMath::Max(Cell.Packed, Press);
            // Use a bounded ridge. Repeated overlapping stamps cut it away inside the path.
            Cell.Rim = FMath::Max(Cell.Rim, Strength * .35f * Edge) * (1 - Press);
        }
    }
    bSurfaceDirty = true;
}

void ASnowExhibit::UpdateSurface(float Seconds)
{
    const bool bRefill = Has(ELayer::Tracks) && Has(ELayer::Refill) && Density > .25f;
    const float Refill = Seconds * (.13f + Density * 2.1f + Wind * .5f);
    if (bRefill)
    {
        for (FCell& Cell : Cells)
        {
            bSurfaceDirty |= Cell.Cut != 0 || Cell.Rim != 0 || Cell.Packed != 0;
            Cell.Cut = FMath::Min(0.f, Cell.Cut + Refill * (1 - .42f * Cell.Packed));
            Cell.Rim = FMath::Max(0.f, Cell.Rim - Refill * .55f);
            Cell.Packed = FMath::Max(0.f, Cell.Packed - Refill * .045f);
        }
    }
    if (!bSurfaceDirty)
        return;

    for (int32 Y = 0; Y < Rows; ++Y)
    {
        for (int32 X = 0; X < Columns; ++X)
        {
            const int32 I = Y * Columns + X;
            const float DX = CellHeight(Y * Columns + FMath::Min(X + 1, Columns - 1)) -
                             CellHeight(Y * Columns + FMath::Max(X - 1, 0));
            const float DY = CellHeight(FMath::Min(Y + 1, Rows - 1) * Columns + X) -
                             CellHeight(FMath::Max(Y - 1, 0) * Columns + X);
            Vertices[I].Z = CellHeight(I);
            Normals[I] = FVector(-DX, -DY, 2 * Step).GetSafeNormal();
            Colors[I] = Has(ELayer::Tracks) ? FLinearColor(Cells[I].Packed, FMath::Min(1.f, Cells[I].Rim / 4), 0, 1)
                                            : FLinearColor(0, 0, 0, 1);
        }
    }
    Terrain->UpdateMeshSection_LinearColor(0, Vertices, Normals, {}, Colors, {}, false);
    bSurfaceDirty = false;
}

void ASnowExhibit::SetPreset(int32 Index)
{
    Weather = (Index + UE_ARRAY_COUNT(Presets)) % UE_ARRAY_COUNT(Presets);
    TargetWind = Presets[Weather].Wind;
    TargetDensity = Presets[Weather].Flakes;
    if (bWeather)
        UpdateCamera(0);
}

void ASnowExhibit::UpdateCamera(float DeltaSeconds)
{
    if (const auto* PC = GetWorld()->GetFirstPlayerController())
    {
        Orbit +=
            DeltaSeconds * 21 * (int32(PC->IsInputKeyDown(EKeys::Right)) - int32(PC->IsInputKeyDown(EKeys::Left)));
        Orbit = FMath::Clamp(Orbit, -55.f, 55.f);
    }
    const FVector Focus = bWeather ? FVector(410, 76, 205) : FVector(-20, 28, 48);
    const FRotator Angle = bWeather ? FRotator(8, 4 + Orbit, 0) : FRotator(-33, 13 + Orbit, 0);
    const FVector Offset = Angle.Vector() * (bWeather ? 990 : 970);
    Camera->SetRelativeLocationAndRotation(Focus - Offset, Angle);
    Camera->SetFieldOfView(bWeather ? 72 : 63);
}

void ASnowExhibit::ReadControls()
{
    auto* PC = GetWorld()->GetFirstPlayerController();
    if (!PC)
        return;

    const FKey LayerKeys[] = {EKeys::Q, EKeys::E, EKeys::T, EKeys::U, EKeys::I, EKeys::O,
                              EKeys::P, EKeys::G, EKeys::H, EKeys::N, EKeys::M, EKeys::Y};
    static_assert(UE_ARRAY_COUNT(LayerKeys) == uint8(ELayer::Count));
    for (int32 I = 0; I < UE_ARRAY_COUNT(LayerKeys); ++I)
    {
        if (PC->WasInputKeyJustPressed(LayerKeys[I]))
        {
            Layers ^= 1 << I;
            bSurfaceDirty = true;
        }
    }
    if (PC->WasInputKeyJustPressed(EKeys::LeftBracket))
        SetPreset(Weather - 1);
    if (PC->WasInputKeyJustPressed(EKeys::RightBracket))
        SetPreset(Weather + 1);
    if (PC->WasInputKeyJustPressed(EKeys::Up))
        TargetWind = FMath::Clamp(TargetWind + .25f, 0.f, 1.f);
    if (PC->WasInputKeyJustPressed(EKeys::Down))
        TargetWind = FMath::Clamp(TargetWind - .25f, 0.f, 1.f);
    if (PC->WasInputKeyJustPressed(EKeys::PageUp))
        TargetDensity = FMath::Clamp(TargetDensity + .25f, 0.f, 1.f);
    if (PC->WasInputKeyJustPressed(EKeys::PageDown))
        TargetDensity = FMath::Clamp(TargetDensity - .25f, 0.f, 1.f);
    if (PC->WasInputKeyJustPressed(EKeys::SpaceBar))
        ThrowBall();
    if (PC->WasInputKeyJustPressed(EKeys::Enter))
    {
        WalkStep = 1;
        WalkClock = 0;
    }
    if (PC->WasInputKeyJustPressed(EKeys::BackSpace))
        ClearSnow();
    if (PC->WasInputKeyJustPressed(EKeys::B))
        ShedSnow();

    if (!bWeather && PC->IsInputKeyDown(EKeys::LeftMouseButton))
    {
        FVector Eye, Ray;
        if (PC->DeprojectMousePositionToWorld(Eye, Ray) && Ray.Z < -.08f)
        {
            Eye -= GetActorLocation();
            FVector2D P(Eye - Ray * Eye.Z / Ray.Z);
            if (FMath::Abs(P.X) < HalfX - 36 && FMath::Abs(P.Y) < HalfY - 36)
            {
                P = FVector2D(Eye + Ray * (HeightAt(P) - Eye.Z) / Ray.Z);
                if (!bDragging || FVector2D::DistSquared(P, LastStep) > FMath::Square(39))
                {
                    const FVector2D Forward = bDragging ? (P - LastStep).GetSafeNormal() : FVector2D(1, 0);
                    const FVector2D Foot = P + FVector2D(-Forward.Y, Forward.X) * StepSide * 10;
                    Stamp(Foot, Forward, {21, 13}, 9);
                    Burst(FVector(Foot, HeightAt(Foot) + 4), 12, 48);
                    LastStep = P;
                    bDragging = true;
                    StepSide = -StepSide;
                }
            }
        }
    }
    else
    {
        bDragging = false;
    }
}

void ASnowExhibit::ThrowBall()
{
    BallPosition = BallStart;
    BallVelocity = (BranchBase - BallStart).GetSafeNormal() * 510;
    BallRotation = FQuat::Identity;
    bBoughHit = false;
    BallLoad = 0;
    PowderClock = 0;
    Burst(FVector(BallPosition, HeightAt(BallPosition) + 6), 36, 120);
}

void ASnowExhibit::RollBall(float Seconds)
{
    if (BallVelocity.IsNearlyZero(6))
    {
        BallVelocity = FVector2D::ZeroVector;
        return;
    }
    const FVector2D Forward = BallVelocity.GetSafeNormal();
    const FVector2D Travel = BallVelocity * Seconds;
    const int32 Steps = FMath::Max(1, FMath::CeilToInt(Travel.Size() / (Step * .8f)));
    for (int32 I = 0; I < Steps; ++I)
    {
        BallPosition += Travel / Steps;
        if (FVector2D::DistSquared(BallPosition, BranchBase) < FMath::Square(Radius + 12))
        {
            BallPosition = BranchBase + (BallPosition - BranchBase).GetSafeNormal() * (Radius + 12);
            if (!bBoughHit)
            {
                ShedSnow();
                bBoughHit = true;
            }
            BallVelocity = FVector2D(-BallVelocity.X * .28f, BallVelocity.Y * .13f);
            break;
        }
        Stamp(BallPosition, Forward, {32, 31}, 12);
    }
    BallVelocity *= FMath::Exp(-.49f * Seconds);
    BallRotation = FQuat(FVector(-Forward.Y, Forward.X, 0), Travel.Size() / Radius) * BallRotation;
    if ((PowderClock -= Seconds) <= 0)
    {
        PowderClock = .05f;
        Burst(FVector(BallPosition + Forward * 26, HeightAt(BallPosition) + 7), 9, 67);
    }
}

void ASnowExhibit::ClearSnow()
{
    for (FCell& Cell : Cells)
        Cell = {Cell.Drift, 0, 0, 0};
    BallPosition = BallStart;
    BallVelocity = FVector2D::ZeroVector;
    BallRotation = FQuat::Identity;
    BranchLoad = .86f;
    BallLoad = 0;
    WalkStep = 0;
    WalkClock = 0;
    LastStep = FVector2D::ZeroVector;
    StepSide = 1;
    bDragging = false;
    Powder.Reset();
    bSurfaceDirty = true;
}

void ASnowExhibit::ShedSnow()
{
    if (!Has(ELayer::Accumulation) || BranchLoad < .09f)
        return;

    for (const FVector& Cap : CapPositions)
        Burst(Cap, FMath::Max(5, FMath::RoundToInt(BranchLoad * 32)), 77);
    BranchLoad = 0;
}

void ASnowExhibit::UpdateAccumulation(float Seconds)
{
    if (Has(ELayer::Accumulation))
    {
        const float Loading = FMath::Max(0.f, Density - .14f) * (1 - Wind * .46f) * Seconds;
        BranchLoad = FMath::Min(1.f, BranchLoad + Loading * .16f);
        if (BallVelocity.IsZero())
            BallLoad = FMath::Min(1.f, BallLoad + Loading * .24f);
    }
    const float VisibleLoad = Has(ELayer::Accumulation) ? BranchLoad : 0;
    for (int32 I = 0; I < BoughCaps.Num(); ++I)
    {
        BoughCaps[I]->SetVisibility(VisibleLoad > .05f);
        BoughCaps[I]->SetRelativeScale3D(CapSizes[I] * (FVector(.74f, .6f, 0) + FVector(.26f, .4f, 1) * VisibleLoad) /
                                         100);
        BoughCaps[I]->SetRelativeLocation(CapPositions[I] - FVector(0, 0, (1 - VisibleLoad) * CapSizes[I].Z * .34f));
    }
    const FVector Center(BallPosition, HeightAt(BallPosition) + Radius - 4);
    Ball->SetRelativeLocationAndRotation(Center, BallRotation);
    BallCap->SetVisibility(Has(ELayer::Accumulation) && BallLoad > .08f);
    BallCap->SetRelativeLocation(Center + FVector(0, 0, Radius * .81f));
    BallCap->SetRelativeScale3D(FVector(.32 + .13 * BallLoad, .32 + .13 * BallLoad, .13 * BallLoad));
    TerrainMaterial->SetVectorParameterValue(TEXT("Ball"), FLinearColor(BallPosition.X, BallPosition.Y, Radius, 0));
}

void ASnowExhibit::Burst(FVector Point, int32 Count, float Energy)
{
    if (!Has(ELayer::Powder))
        return;

    const int32 Clamped = FMath::Min(Count, 720 - Powder.Num());
    for (int32 I = 0; I < Clamped; ++I)
    {
        const FVector Scatter = Random.VRand();
        Powder.Add({Point + Scatter * Random.FRandRange(1, 15), Scatter * Energy + FVector(12, 5, Energy * .42f), 0,
                    float(Random.FRandRange(.58f, 1.20f)), float(Random.FRandRange(4, 14))});
    }
}

void ASnowExhibit::UpdateAir(float Seconds)
{
    const auto& Look = Presets[Weather];
    const FVector Right = Camera->GetRightVector(), Up = Camera->GetUpVector();
    TArray<FVector> Points;
    TArray<FVector> AirNormals;
    TArray<FVector2D> UVs;
    TArray<FLinearColor> Tints;
    auto Draw = [&](FVector Point, float Width, float Height, float Lean, FLinearColor Color)
    {
        const FVector U = Up * Height + Right * Lean;
        const FVector R = Right * Width;
        Points.Append({Point - R - U, Point + R - U, Point + R + U, Point - R + U});
        UVs.Append({{0, 0}, {1, 0}, {1, 1}, {0, 1}});
        for (int32 I = 0; I < 4; ++I)
        {
            Tints.Add(Color);
            AirNormals.Add(-Camera->GetForwardVector());
        }
    };

    const FVector WindVector(54 + Wind * 490, 19 + Wind * 150, 0);
    const int32 FallingCount = Has(ELayer::Flakes) ? FMath::RoundToInt(Density * 960) : 0;
    Flakes.SetNum(FallingCount);
    const FLinearColor FlakeColor = (Look.Sky + Look.Light * .56f).GetClamped(0.f, 1.f);
    for (FParticle& Item : Flakes)
    {
        if (Item.Lifetime <= 0 || Item.Position.Z < -22 || Item.Position.X > 1300)
        {
            Item = {FVector(Random.FRandRange(-890, 1170), Random.FRandRange(-790, 790), Random.FRandRange(45, 630)),
                    FVector(0, 0, -Random.FRandRange(46, 145)), 0, 1, float(Random.FRandRange(.65f, 2.4f))};
        }
        Item.Age += Seconds;
        Item.Position +=
            (Item.Velocity + WindVector * .48 + FVector(0, 26 * FMath::Sin(Item.Age * 3 + Item.Size), 0)) * Seconds;
        FLinearColor Tint = FlakeColor;
        Tint.A = FMath::Min(.75f, Item.Age * 6);
        Draw(Item.Position, Item.Size, Item.Size * (1 + Wind * .8f), -Item.Size * Wind, Tint);
    }

    const int32 StreamCount = Has(ELayer::Spindrift) ? FMath::RoundToInt(FMath::Square(Wind) * 430) : 0;
    Streams.SetNum(StreamCount);
    for (FParticle& Item : Streams)
    {
        if (Item.Lifetime <= 0 || Item.Age >= Item.Lifetime)
        {
            const float Lane = Random.FRandRange(-2, 2) * 165;
            Item = {FVector(Random.FRandRange(-720, 680), Lane + Random.FRandRange(-20, 20), 0),
                    FVector(Random.FRandRange(.72f, 1.35f), 2 * Random.FRand(), 0), 0,
                    float(Random.FRandRange(.45f, 1.35f)), float(Random.FRandRange(3, 11))};
        }
        Item.Age += Seconds;
        Item.Position += (WindVector * Item.Velocity.X + FVector(0, Item.Velocity.Y * 27, 0)) * Seconds;
        const float Phase = FMath::Sin(PI * FMath::Clamp(Item.Age / Item.Lifetime, 0.f, 1.f));
        FVector P = Item.Position;
        P.Z = HeightAt(FVector2D(P)) + 3 + Phase * Item.Size * 1.2f;
        FLinearColor Tint = FlakeColor;
        Tint.A = Phase * .26f;
        Draw(P, Item.Size * (2 + 5 * Wind), Item.Size * .52f, 0, Tint);
    }

    for (int32 I = Powder.Num() - 1; I >= 0; --I)
    {
        FParticle& Puff = Powder[I];
        Puff.Age += Seconds;
        if (Puff.Age >= Puff.Lifetime)
        {
            Powder.RemoveAtSwap(I, EAllowShrinking::No);
            continue;
        }
        Puff.Velocity.Z -= Seconds * 153;
        Puff.Velocity *= FMath::Exp(-1.6f * Seconds);
        Puff.Position += (Puff.Velocity + WindVector * .24f) * Seconds;
        const float Floor = HeightAt(FVector2D(Puff.Position)) + 3;
        if (Puff.Position.Z < Floor)
        {
            Puff.Position.Z = Floor;
            Puff.Velocity.Z = FMath::Max(0., -.19 * Puff.Velocity.Z);
        }
        if (Has(ELayer::Powder))
        {
            const float Phase = Puff.Age / Puff.Lifetime;
            const float Extent = Puff.Size * (1 + Phase * 1.7f);
            FLinearColor Tint = FlakeColor;
            Tint.A = (1 - Phase) * .38f;
            Draw(Puff.Position, Extent * (1 + Wind * .5f), Extent, 0, Tint);
        }
    }
    if (Points.IsEmpty())
    {
        if (AirVertexCount)
            Air->ClearMeshSection(0);
    }
    else if (AirVertexCount == Points.Num())
    {
        Air->UpdateMeshSection_LinearColor(0, Points, AirNormals, UVs, Tints, {}, false);
    }
    else
    {
        TArray<int32> Indices;
        Indices.Reserve(Points.Num() * 3 / 2);
        for (int32 At = 0; At < Points.Num(); At += 4)
            AddQuad(Indices, At);
        Air->CreateMeshSection_LinearColor(0, Points, Indices, AirNormals, UVs, Tints, {}, false, false);
    }
    AirVertexCount = Points.Num();
}

void ASnowExhibit::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    ReadControls();
    UpdateCamera(DeltaSeconds);
    const float Seconds = FMath::Min(DeltaSeconds, .08f);
    Wind = FMath::FInterpTo(Wind, TargetWind, Seconds, 2.6f);
    Density = FMath::FInterpTo(Density, TargetDensity, Seconds, 2.1f);

    if (WalkStep > 0 && (WalkClock -= Seconds) <= 0)
    {
        const FVector2D Forward(.93f, -.36f);
        const FVector2D P =
            FVector2D(-410, 65) + Forward * WalkStep * 48 + FVector2D(.36f, .93f) * (WalkStep % 2 ? -12 : 12);
        Stamp(P, Forward, {21, 13}, 10);
        Burst(FVector(P, HeightAt(P) + 5), 12, 49);
        WalkClock = .24f;
        WalkStep = (WalkStep == 9) ? 0 : WalkStep + 1;
    }
    RollBall(Seconds);
    SurfaceClock += Seconds;
    if (SurfaceClock >= 1.f / 18)
    {
        UpdateSurface(SurfaceClock);
        SurfaceClock = 0;
    }

    const FWeather& Look = Presets[Weather];
    const FVector S = Look.Sun.GetSafeNormal();
    const float Storm = FMath::SmoothStep(.56f, 1.f, Density);
    const float Haze = Look.Haze + Storm * .00043f;
    const FLinearColor Horizon = FMath::Lerp(Look.Horizon, FLinearColor(.65f, .72f, .79f), Storm * .35f);
    FLinearColor Fog = Horizon;
    Fog.A = Haze;
    const FLinearColor Sun(S.X, S.Y, S.Z, 1);
    for (auto* Material : {TerrainMaterial.Get(), BallMaterial.Get(), CapMaterial.Get(), WoodMaterial.Get()})
    {
        Material->SetVectorParameterValue(TEXT("Fog"), Fog);
        Material->SetVectorParameterValue(TEXT("Sun"), Sun);
        Material->SetVectorParameterValue(TEXT("Direct"), Look.Light);
        Material->SetVectorParameterValue(TEXT("SkyFill"), Has(ELayer::SkyTint) ? Look.Sky : Look.Sky.Desaturate(1));
        Material->SetVectorParameterValue(
            TEXT("Layers"),
            FLinearColor(Has(ELayer::Grains), Has(ELayer::Glints), Has(ELayer::EdgeLight), Material == BallMaterial));
    }
    SkyMaterial->SetVectorParameterValue(TEXT("Sun"), Sun);
    SkyMaterial->SetVectorParameterValue(TEXT("Horizon"), Horizon);
    SkyMaterial->SetVectorParameterValue(TEXT("Zenith"), Look.Zenith);
    SkyMaterial->SetVectorParameterValue(TEXT("SunColor"), Look.Light);
    SkyMaterial->SetVectorParameterValue(TEXT("Optics"),
                                         FLinearColor(1 - Storm * .94f, Look.Halo, Has(ELayer::Halo), Look.DiscSize));
    UpdateAccumulation(Seconds);
    UpdateAir(Seconds);
}
