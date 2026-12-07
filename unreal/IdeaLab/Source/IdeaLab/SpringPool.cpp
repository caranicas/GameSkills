#include "SpringPool.h"
#include "WaterSurfaceGrid.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
const FVector2D Roots[] = {{-43, -7}, {15, -35}, {5, 43}, {-87, 40}, {40, 82}, {-53, -110}, {80, -105}};
const float LeafSizes[] = {13, 21, 16, 19, 15, 17, 11};
constexpr float OutletCenterY = -29.5f, OutletHalfWidth = 13.5f;
} // namespace
ASpringPool::ASpringPool()
{
    PrimaryActorTick.bCanEverTick = true;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Basin origin")));
    Surface = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Simulated water"));
    Surface->SetupAttachment(RootComponent);
    Stream = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Falling water parcels"));
    Stream->SetupAttachment(RootComponent);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    Stream->SetStaticMesh(Sphere.Object);
    Stream->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Stream->SetCastShadow(false);
    FallingSheet = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Continuous falling stream"));
    FallingSheet->SetupAttachment(RootComponent);
    FallingSheet->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    FallingSheet->SetCastShadow(false);
    for (int32 I = 0; I < UE_ARRAY_COUNT(Roots); ++I)
    {
        auto* Pad =
            CreateDefaultSubobject<UProceduralMeshComponent>(*FString::Printf(TEXT("Lily pad %d"), I + 1));
        Pad->SetupAttachment(RootComponent);
        Pads.Add(Pad);
    }
}

void ASpringPool::OnConstruction(const FTransform& T)
{
    Super::OnConstruction(T);
    RebuildSurfaces();
}

void ASpringPool::RebuildSurfaces()
{
    BuildWaterGrid(
        Surface, NX - 1, NY - 1,
        [](float U, float V) { return FVector((U - .5f) * (NX - 1) * Cell, (V - .5f) * (NY - 1) * Cell, 0); },
        SurfaceMaterial);
    Stream->SetMaterial(0, StreamMaterial);
    for (int32 I = 0; I < Pads.Num(); ++I)
    {
        // A radial fan with an open sinus, a shallow bowl and a slightly scalloped rim.
        float Radius = LeafSizes[I];
        BuildWaterGrid(
            Pads[I], 44, 6,
            [Radius](float U, float V)
            {
                float A = .18f + (1 - U) * (2 * PI - .38f), R = V * Radius * (1 + .035f * FMath::Sin(A * 9));
                return FVector(R * FMath::Cos(A), R * FMath::Sin(A) * .92f,
                               1.1f * V * V + .18f * FMath::Cos(A * 10) * V);
            },
            LeafMaterial);
        Pads[I]->SetRelativeLocationAndRotation(FVector(Roots[I], .9f), FRotator(0, I * 81.f, 0));
    }
}

void ASpringPool::BeginPlay()
{
    Super::BeginPlay();
    FallingSheet->SetMaterial(0, StreamMaterial);
    Heights.Init(0, NX * NY);
    Speeds.Init(0, NX * NY);
    for (const FVector2D& P : Roots)
    {
        PadXY.Add(P);
        PadVelocity.Add(FVector2D::ZeroVector);
    }
    Positions.SetNum(NX * NY);
    Normals.SetNum(NX * NY);
    for (int32 Y = 0; Y < NY; ++Y)
        for (int32 X = 0; X < NX; ++X)
            Positions[Y * NX + X] = FVector((X - (NX - 1) * .5f) * Cell, (Y - (NY - 1) * .5f) * Cell, 0);
    SetRunning(false);
}
void ASpringPool::SetRunning(bool Run)
{
    SetActorTickEnabled(Run);
    Bank = 0;
}
void ASpringPool::ToggleFlow()
{
    bFlow = !bFlow;
}

float ASpringPool::Sample(FVector2D P) const
{
    float X = FMath::Clamp(float(P.X / Cell + (NX - 1) * .5), 0.f, float(NX - 1) - .001f);
    float Y = FMath::Clamp(float(P.Y / Cell + (NY - 1) * .5), 0.f, float(NY - 1) - .001f);
    int32 I = int32(Y) * NX + int32(X);
    return FMath::BiLerp(Heights[I], Heights[I + 1], Heights[I + NX], Heights[I + NX + 1],
                         float(X - int32(X)), float(Y - int32(Y)));
}

void ASpringPool::Splash(FVector P, float Strength)
{
    const int32 X = FMath::RoundToInt(P.X / Cell + (NX - 1) * .5);
    const int32 Y = FMath::RoundToInt(P.Y / Cell + (NY - 1) * .5);
    if (X < 3 || Y < 3 || X >= NX - 3 || Y >= NY - 3)
        return;
    // Spread the displaced volume across the footprint of the impact.
    constexpr float Kernel[] = {1.f, 4.f, 6.f, 4.f, 1.f};
    for (int32 DY = -2; DY <= 2; ++DY)
        for (int32 DX = -2; DX <= 2; ++DX)
        {
            const int32 I = (Y + DY) * NX + X + DX;
            const float Push = Strength * Kernel[DX + 2] * Kernel[DY + 2] / 64.f;
            Speeds[I] -= Push;
            for (int32 Offset : {-1, 1, -NX, NX})
                Speeds[I + Offset] += Push * .25f;
        }
    ++ImpactCount;
}

void ASpringPool::Advance()
{
    Clock += Step;
    if (bFlow)
        SpawnBank += Step * (220 + 115 * FMath::Sin(Clock * 5.3f));
    while (SpawnBank >= 1)
    {
        SpawnBank -= 1;
        Parcels.Add({FVector(-117, Random.FRandRange(OutletCenterY - OutletHalfWidth,
                                                     OutletCenterY + OutletHalfWidth), 102 + Random.FRandRange(-2, 2)),
                     FVector(Random.FRandRange(93, 108), Random.FRandRange(-4, 4), -5)});
    }
    // Short-range pressure and viscosity couple neighboring falling parcels.
    // The stream contains roughly 100 parcels at steady state.
    for (int32 I = 0; I < Parcels.Num(); ++I)
    {
        auto& A = Parcels[I];
        for (int32 J = I + 1; J < Parcels.Num(); ++J)
        {
            auto& B = Parcels[J];
            FVector D = A.P - B.P;
            double R2 = D.SizeSquared();
            if (R2 >= 49 || R2 < .0001)
                continue;
            double R = FMath::Sqrt(R2), W = 1 - R / 7;
            FVector Impulse = (D * (160 * W * W / R) + (B.V - A.V) * (.95 * W)) * Step;
            A.V += Impulse;
            B.V -= Impulse;
        }
    }
    for (int32 I = Parcels.Num() - 1; I >= 0; --I)
    {
        auto& P = Parcels[I];
        P.Age += Step;
        P.V.Z -= 980 * Step;
        P.P += P.V * Step;
        if (P.P.Z <= Sample(FVector2D(P.P)))
        {
            Splash(P.P, FMath::Clamp(float(-P.V.Z) * .36f, 0.f, 180.f));
            Parcels.RemoveAtSwap(I, EAllowShrinking::No);
        }
    }
    // Linear shallow-water equations in wave form. c*dt/dx = 0.20.
    constexpr float WaveSpeed = 92, Coeff = WaveSpeed * WaveSpeed * Step / (Cell * Cell);
    for (int32 Y = 1; Y < NY - 1; ++Y)
        for (int32 X = 1; X < NX - 1; ++X)
        {
            int32 I = Y * NX + X;
            float Lap = Heights[I - 1] + Heights[I + 1] + Heights[I - NX] + Heights[I + NX] - 4 * Heights[I];
            int32 Edge = FMath::Min(FMath::Min(X, NX - 1 - X), FMath::Min(Y, NY - 1 - Y));
            float Damp = Edge < 5 ? .960f : .996f;
            Speeds[I] = (Speeds[I] + Coeff * Lap) * Damp;
        }
    for (int32 I = 0; I < Heights.Num(); ++I)
        Heights[I] += Speeds[I] * Step;
    for (int32 I = 0; I < PadXY.Num(); ++I)
    {
        FVector2D P = PadXY[I];
        FVector2D Slope(Sample(P + FVector2D(Cell, 0)) - Sample(P - FVector2D(Cell, 0)),
                        Sample(P + FVector2D(0, Cell)) - Sample(P - FVector2D(0, Cell)));
        PadVelocity[I] += (-Slope * (110. / (2 * Cell)) + (Roots[I] - P) * .9 - PadVelocity[I] * 1.2) * Step;
        PadXY[I] += PadVelocity[I] * Step;
    }
}

void ASpringPool::RenderWater()
{
    for (int32 Y = 0; Y < NY; ++Y)
        for (int32 X = 0; X < NX; ++X)
        {
            int32 I = Y * NX + X;
            Positions[I].Z = Heights[I];
            int32 L = I - (X > 0), R = I + (X < NX - 1), B = I - NX * (Y > 0), F = I + NX * (Y < NY - 1);
            Normals[I] = FVector(Heights[L] - Heights[R], Heights[B] - Heights[F], 2 * Cell).GetSafeNormal();
        }
    Surface->UpdateMeshSection_LinearColor(0, Positions, Normals, {}, {}, {});
    for (int32 I = 0; I < PadXY.Num(); ++I)
    {
        const FVector2D P = PadXY[I];
        const float R = LeafSizes[I] * .48f;
        double L = Sample(P - FVector2D(R, 0)), H = Sample(P + FVector2D(R, 0));
        double B = Sample(P - FVector2D(0, R)), F = Sample(P + FVector2D(0, R));
        FQuat Tilt =
            FQuat::FindBetweenNormals(FVector::UpVector, FVector(L - H, B - F, 2 * R).GetSafeNormal());
        Pads[I]->SetRelativeLocationAndRotation(FVector(P, (L + H + B + F) * .25 + .85),
                                                Tilt * FRotator(0, I * 81.f, 0).Quaternion());
    }
    RenderStream();
}

void ASpringPool::RenderStream()
{
    // Reconstruct cross sections at equal intervals of travel time. This keeps the
    // lip, trailing edge and landing point attached to the simulated water.
    constexpr int32 Rows = 25, Columns = 9;
    constexpr float Interval = .022f, Radius = .063f;
    struct FSection
    {
        FVector Center = FVector::ZeroVector;
        float HalfWidth = 0.f;
        bool Dense = false;
    };
    FSection Sections[Rows];
    float First = MAX_flt, Last = 0.f;
    for (const FParcel& P : Parcels)
    {
        First = FMath::Min(First, P.Age);
        Last = FMath::Max(Last, P.Age);
    }

    TArray<FVector> Vertices, SheetNormals;
    TArray<FVector2D> UV;
    TArray<int32> Indices;
    uint32 Bands = 0;
    for (int32 Row = 0; Row < Rows && !Parcels.IsEmpty(); ++Row)
    {
        const float Age = FMath::Clamp(Row * Interval, First, Last);
        FSection& S = Sections[Row];
        double Weight = 0., Y2 = 0.;
        for (const FParcel& P : Parcels)
        {
            const float W = FMath::Square(FMath::Max(0.f, 1.f - FMath::Abs(P.Age - Age) / Radius));
            // Align nearby samples to this section before averaging their positions.
            const FVector AtSection = P.P + P.V * (Age - P.Age);
            S.Center += W * AtSection;
            Y2 += W * AtSection.Y * AtSection.Y;
            Weight += W;
        }
        if (Weight > 0.)
        {
            S.Center /= Weight;
            const double Spread = FMath::Sqrt(FMath::Max(0., Y2 / Weight - S.Center.Y * S.Center.Y));
            S.HalfWidth = FMath::Clamp(1.62 * Spread, 3., 15.);
            // A handful of parcels near the lip under-samples the known outlet width.
            const float FreeFall = FMath::SmoothStep(0.f, .25f, Age);
            S.Center.Y = FMath::Lerp(double(OutletCenterY), S.Center.Y, .16 + FreeFall * .64);
            S.HalfWidth = FMath::Lerp(OutletHalfWidth, S.HalfWidth, .2f + FreeFall * .65f);
        }
        S.Dense = Weight >= 1.5;
        const float V = Age / .46f;
        // Round folds across the curtain catch narrow moving highlights.
        const FVector Face = FVector(980.f * Age, 0., 100.f).GetSafeNormal();
        for (int32 Col = 0; Col < Columns; ++Col)
        {
            const float U = float(Col) / (Columns - 1);
            const float Phase = U * 12.f + Age * 14.f - Clock * 2.6f;
            Vertices.Add(S.Center + FVector(0., (2.f * U - 1.f) * S.HalfWidth, 0.) +
                         Face * (.85f * FMath::Sin(Phase) + .35f * FMath::Sin(Phase * 1.8f)));
            SheetNormals.Add((Face - FVector(0., .49f * FMath::Cos(Phase), 0.)).GetSafeNormal());
            UV.Emplace(U, V);
            if (Row && Col && S.Dense && Sections[Row - 1].Dense &&
                Row * Interval >= First && (Row - 1) * Interval < Last)
            {
                const int32 I = Vertices.Num() - 1;
                Bands |= 1u << Row;
                Indices.Append({I - Columns - 1, I - Columns, I, I - Columns - 1, I, I - 1});
            }
        }
    }
    if (!Bands)
    {
        if (RenderedSheetBands)
            FallingSheet->ClearMeshSection(0);
    }
    else if (Bands != RenderedSheetBands)
        FallingSheet->CreateMeshSection_LinearColor(0, Vertices, Indices, SheetNormals, UV, {}, {}, false);
    else
        FallingSheet->UpdateMeshSection_LinearColor(0, Vertices, SheetNormals, UV, {}, {});
    RenderedSheetBands = Bands;

    int32 Drop = 0;
    for (const FParcel& P : Parcels)
    {
        const FSection& S = Sections[FMath::Clamp(FMath::RoundToInt(P.Age / Interval), 0, Rows - 1)];
        if (S.Dense && FMath::Abs(P.P.Y - S.Center.Y) < S.HalfWidth + 1.5f)
            continue;
        FTransform T(FQuat::FindBetweenNormals(FVector::UpVector, P.V.GetSafeNormal()), P.P,
                     FVector(.019, .019, FMath::Clamp(P.V.Size() * .00015, .024, .074)));
        if (Drop < Stream->GetInstanceCount())
            Stream->UpdateInstanceTransform(Drop, T, false, false, true);
        else
            Stream->AddInstance(T);
        ++Drop;
    }
    while (Stream->GetInstanceCount() > Drop)
        Stream->RemoveInstance(Stream->GetInstanceCount() - 1);
    Stream->MarkRenderStateDirty();
}

void ASpringPool::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    Bank += FMath::Min(DeltaSeconds, .08f);
    while (Bank >= Step)
    {
        Advance();
        Bank -= Step;
    }
    RenderWater();
}
void ASpringPool::PoolReadings()
{
    if (Heights.IsEmpty())
        return;
    double Peak = 0, PadTilt = 0;
    for (float H : Heights)
        Peak = FMath::Max(Peak, FMath::Abs(double(H)));
    for (const auto& P : Pads)
        PadTilt = FMath::Max(PadTilt,
                             FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(P->GetUpVector().Z, -1., 1.))));
    UE_LOG(LogTemp, Display, TEXT("SpringPool flow=%d parcels=%d impacts=%d peakCm=%.3f maxPadTiltDeg=%.3f"),
           bFlow, Parcels.Num(), ImpactCount, Peak, PadTilt);
}
