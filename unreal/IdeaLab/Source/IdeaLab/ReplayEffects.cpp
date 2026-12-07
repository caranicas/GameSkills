#include "ReplayEffects.h"
#include "EffectCards.h"
#include "Camera/PlayerCameraManager.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "Engine/GameViewportClient.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"
#include "Styling/CoreStyle.h"

namespace
{
constexpr float RiseTime = 1.35f;
FVector Rise(float Age)
{
    const float U = FMath::Clamp(Age / RiseTime, 0.f, 1.f);
    return FVector(6 * U, 13 * U + 1.7f * FMath::Sin(U * 8), 9 + 337 * U * (1.48f - .48f * U));
}

FVector StarPosition(FVector Velocity, float T)
{
    return Velocity * ((1. - FMath::Exp(-1.32 * T)) / 1.32) + FVector(0, 3.2 * T * T, -23 * T * T);
}

constexpr int32 Across = 83, Along = 109;
constexpr float Cell = 4.f, TimeRange = 12.f, MaxFlameLife = 2.3f;
constexpr float MaxSmokeLife = 3.6f;
FVector PoolPoint(int32 X, int32 Y)
{
    return FVector((X - (Across - 1) * .5f) * Cell, (Y - (Along - 1) * .5f) * Cell, 0);
}
float FilmDensity(FVector P)
{
    // Lobes share a channel through the middle; the two holes and the outer island
    // are sampled by both the surface renderer and the front propagation.
    float X = P.X + 9 * FMath::Sin(P.Y * .041) + 5 * FMath::Sin(P.Y * .10 + P.X * .028);
    float Y = P.Y + 11 * FMath::Sin(P.X * .054);
    auto Lobe = [&](float CX, float CY, float RX, float RY)
    { return 1.f - FMath::Square((X - CX) / RX) - FMath::Square((Y - CY) / RY); };
    float Body = FMath::Max3(Lobe(-20, 63, 77, 99), Lobe(23, -44, 69, 91), Lobe(-63, -96, 37, 55));
    Body = FMath::Min3(Body, -Lobe(-14, 2, 23, 25), -Lobe(6, 88, 14, 19));
    Body = FMath::Max(Body, Lobe(101, 89, 14, 27));
    return FMath::SmoothStep(-.04f, .24f, Body);
}
} // namespace

AReplayEffects::AReplayEffects()
{
    PrimaryActorTick.bCanEverTick = true;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Study origin")));
    Particles = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Visual particles"));
    Water = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Oil pool"));
    Smoke = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Oil smoke"));
    for (auto* Mesh : {Particles.Get(), Water.Get(), Smoke.Get()})
    {
        Mesh->SetupAttachment(RootComponent);
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->SetCastShadow(false);
    }
}
void AReplayEffects::BeginPlay()
{
    Super::BeginPlay();
    BuildPool();
    Smoke->SetMaterial(0, SmokeMaterial);
    Water->SetMaterial(0, SlickMaterial);
    Slick = Water->CreateDynamicMaterialInstance(0);
    SelectStudy(false, false);
    if (auto* Viewport = GetWorld()->GetGameViewport())
    {
        auto HintText = [this]()
        {
            if (bFirework)
                return FText::FromString(TEXT("Space  |  Launch firework"));
            return FText::FromString(BurnAge < 0 ? TEXT("Space  |  Ignite slick") : TEXT("Space  |  Reset slick"));
        };
        Hint = SNew(SOverlay)
            .Visibility_Lambda([this]() { return bOil || bFirework ? EVisibility::HitTestInvisible : EVisibility::Collapsed; })
            + SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Bottom).Padding(0, 0, 0, 20)
            [
                SNew(STextBlock)
                .Font(FCoreStyle::GetDefaultFontStyle("Regular", 14))
                .ShadowOffset(FVector2D(1, 1))
                .ShadowColorAndOpacity(FLinearColor::Black)
                .Text_Lambda(HintText)
            ];
        Viewport->AddViewportWidgetContent(Hint.ToSharedRef());
    }
}
void AReplayEffects::EndPlay(const EEndPlayReason::Type Reason)
{
    if (auto* Viewport = GetWorld()->GetGameViewport(); Viewport && Hint)
        Viewport->RemoveViewportWidgetContent(Hint.ToSharedRef());
    Hint.Reset();
    Super::EndPlay(Reason);
}
void AReplayEffects::SelectStudy(bool Firework, bool Oil)
{
    bFirework = Firework;
    bOil = Oil;
    Blooms.Reset();
    BurnAge = -1;
    Particles->ClearAllMeshSections();
    Smoke->ClearAllMeshSections();
    Particles->SetMaterial(0, Firework ? SparkMaterial : FlameMaterial);
    Water->SetVisibility(Oil);
    if (Slick)
        Slick->SetScalarParameterValue(TEXT("BurnAge"), BurnAge);
    SetActorTickEnabled(Firework || Oil);
}
void AReplayEffects::Replay()
{
    if (bFirework)
    {
        FBloom& B = Blooms.AddDefaulted_GetRef();
        B.Origin = FVector(0, float(Random.FRandRange(-9, 9)), 0);
        constexpr int32 Count = 128;
        const float Rotation = float(Random.FRandRange(0.f, 2 * PI));
        for (int32 I = 0; I < Count; ++I)
        {
            const float Z = 1 - 2 * (I + .5f) / Count, R = FMath::Sqrt(1 - Z * Z);
            const float Angle = I * 2.399963f + Rotation + float(Random.FRandRange(-.08f, .08f));
            const FVector Dir(R * FMath::Cos(Angle), R * FMath::Sin(Angle), Z);
            B.Stars.Add({Dir * float(Random.FRandRange(222, 275)), float(Random.FRandRange(1.50f, 2.66f)),
                         float(Random.FRandRange(0.f, 2 * PI)), float(Random.FRandRange(.70f, 1.32f))});
        }
    }
    else if (bOil)
    {
        BurnAge = BurnAge < 0 ? 0.f : -1.f;
        if (Slick)
            Slick->SetScalarParameterValue(TEXT("BurnAge"), BurnAge);
    }
}
void AReplayEffects::RenderFireworks(FVector Eye)
{
    FEffectCards Cards;
    auto Streak = [&](FVector A, FVector B, float W, FLinearColor Color)
    {
        FVector Side = FVector::CrossProduct(B - A, Eye - A).GetSafeNormal();
        Cards.Strip(A, B, Side, W * .64f, W, Color);
    };
    for (const FBloom& B : Blooms)
    {
        for (int32 K = 0; K < 23; ++K)
        {
            const float T = B.Age - K * .022f;
            if (T <= 0 || T > RiseTime)
                continue;
            const float F = 1.f - K / 23.f;
            const FVector Spark = B.Origin + Rise(T) - FVector(0, 0, 2.f * (1 - F));
            Streak(Spark - FVector(0, .4, 2.6), Spark, .5f + F * 1.3f,
                   FLinearColor(1, .35f + .46f * F, .085f, F * F));
        }
        const float Age = B.Age - RiseTime;
        if (Age < 0)
            continue;
        const FVector Center = B.Origin + Rise(RiseTime);
        if (Age < .13f)
        {
            float F = 1 - Age / .13f;
            Streak(Center - FVector(0, 0, 6 * F), Center + FVector(0, 0, 6 * F), 7 * F,
                   FLinearColor(1, .95f, .72f, F));
        }
        for (const FStar& S : B.Stars)
        {
            const float Tail = .16f + .27f * FMath::Min(Age, 1.f);
            for (int32 K = 0; K < 8; ++K)
            {
                const float End = Age - Tail * K / 8.f;
                if (End <= 0 || End > S.Life)
                    continue;
                const float Start = FMath::Max(0.f, End - Tail / 8.f);
                float Fade = 1.f - FMath::SmoothStep(.30f, 1.f, End / S.Life);
                float Twinkle = FMath::Lerp(1.f, .58f + .42f * FMath::Cos(End * 25 + S.Phase),
                                            FMath::SmoothStep(.5f, 1.f, End / S.Life));
                const float Trail = 1.f - K / 8.f;
                const float Glow = FMath::Clamp(Fade * Twinkle * Trail * Trail, 0.f, 1.f);
                Streak(Center + StarPosition(S.Velocity, Start), Center + StarPosition(S.Velocity, End),
                       S.Width * (.48f + .67f * Trail),
                       FLinearColor(1, .30f + .45f * Fade, .035f + .19f * Fade, Glow));
            }
        }
    }
    Cards.Draw(Particles);
}

void AReplayEffects::BuildPool()
{
    TArray<FVector> Points, Normals;
    TArray<FVector2D> UV;
    TArray<int32> Indices;
    TArray<float> Density, TravelCost, Life, Arrival;
    TArray<FLinearColor> Colors;
    const int32 Count = Across * Along;
    Arrival.Init(MAX_flt, Count);
    int32 Seed = 0;
    double Nearest = DBL_MAX;
    for (int32 Y = 0; Y < Along; ++Y)
        for (int32 X = 0; X < Across; ++X)
        {
            const int32 I = Y * Across + X;
            const FVector P = PoolPoint(X, Y);
            Points.Add(P);
            Normals.Add(FVector::UpVector);
            UV.Emplace(float(X) / (Across - 1), float(Y) / (Along - 1));
            const float D = FilmDensity(P);
            Density.Add(D);
            // Broad meanders give adjacent parts of the sheen different timing.
            const float Bend = P.X * .067f + 2.5f * FMath::Sin(P.Y * .039f)
                               + .85f * FMath::Sin(P.X * .048f + P.Y * .066f);
            const float Lane = .5f + .5f * FMath::Cos(Bend);
            const float Patch = FMath::PerlinNoise2D(FVector2D(P.X, P.Y) * .033f);
            TravelCost.Add(.32f + 2.8f * Lane * Lane + .55f * (1 - D) + .25f * (1 + Patch));
            Life.Add(FMath::Clamp(.9f + .75f * Lane + Patch * 1.1f, .52f, MaxFlameLife));
            const double Dist = FVector::DistSquared(P, FVector(-34, 161, 0));
            if (D > .30f && Dist < Nearest)
            {
                Nearest = Dist;
                Seed = I;
            }
            if (X && Y)
                Indices.Append({I - Across - 1, I - 1, I, I - Across - 1, I, I - Across});
        }
    struct FVisit { int32 Index; float Time; };
    TArray<FVisit> Queue;
    auto Earlier = [](const FVisit& A, const FVisit& B) { return A.Time < B.Time; };
    Arrival[Seed] = 0;
    Queue.HeapPush(FVisit{Seed, 0}, Earlier);
    float Latest = 0;
    while (!Queue.IsEmpty())
    {
        FVisit Visit;
        Queue.HeapPop(Visit, Earlier, EAllowShrinking::No);
        const int32 I = Visit.Index;
        if (Visit.Time > Arrival[I])
            continue;
        Latest = FMath::Max(Latest, Visit.Time);
        for (const FIntPoint Offset : {FIntPoint(1, 0), FIntPoint(-1, 0), FIntPoint(0, 1), FIntPoint(0, -1),
                                       FIntPoint(1, 1), FIntPoint(-1, 1), FIntPoint(1, -1), FIntPoint(-1, -1)})
        {
            const int32 X = I % Across + Offset.X, Y = I / Across + Offset.Y;
            if (X < 0 || X >= Across || Y < 0 || Y >= Along)
                continue;
            const int32 J = Y * Across + X;
            const bool Diagonal = Offset.X && Offset.Y;
            if (Density[J] <= .025f || (Diagonal &&
                (Density[I + Offset.X] <= .025f || Density[I + Offset.Y * Across] <= .025f)))
                continue;
            const float Step = .5f * (TravelCost[I] + TravelCost[J]) * (Diagonal ? UE_SQRT_2 : 1.f);
            const float Next = Visit.Time + Step;
            if (Next < Arrival[J])
            {
                Arrival[J] = Next;
                Queue.HeapPush(FVisit{J, Next}, Earlier);
            }
        }
    }
    FRandomStream Seeds(179);
    const float PlaybackScale = 5.9f / FMath::Max(Latest, 1.f);
    for (int32 I = 0; I < Count; ++I)
    {
        const FVector P = Points[I];
        const bool Reachable = Arrival[I] < MAX_flt;
        float ShadeTime = Arrival[I];
        // Pad the timing outside the film by one vertex for GPU interpolation.
        // The propagation field and flame sites still end at the shoreline.
        if (!Reachable && Density[I] <= .025f)
        {
            for (int32 Y = FMath::Max(0, I / Across - 1); Y <= FMath::Min(Along - 1, I / Across + 1); ++Y)
                for (int32 X = FMath::Max(0, I % Across - 1); X <= FMath::Min(Across - 1, I % Across + 1); ++X)
                    ShadeTime = FMath::Min(ShadeTime, Arrival[Y * Across + X]);
        }
        const float Start = ShadeTime == MAX_flt ? TimeRange : ShadeTime * PlaybackScale;
        Colors.Emplace(Density[I], Start / TimeRange, Life[I] / MaxFlameLife, 1.f);
        if (!Reachable)
            continue;
        BurnEnd = FMath::Max(BurnEnd, Start + Life[I]);
        if (Density[I] > .15f && Seeds.FRand() < .22f)
        {
            const FVector Offset(Seeds.FRandRange(-1.5f, 1.5f), Seeds.FRandRange(-1.5f, 1.5f), 0);
            FlameSites.Add({P + Offset, Start, float(Seeds.FRandRange(0, 2 * PI)),
                            float(Seeds.FRandRange(8, 22)), Life[I]});
        }
    }
    Water->CreateMeshSection_LinearColor(0, Points, Indices, Normals, UV, Colors, {}, false);
}
void AReplayEffects::RenderFlames(FVector Eye)
{
    FEffectCards Cards;
    if (BurnAge >= 0 && BurnAge < BurnEnd)
    {
        for (const FFlameSite& S : FlameSites)
        {
            const float Age = BurnAge - S.Arrival;
            if (Age <= 0 || Age >= S.Life)
                continue;
            const float U = Age / S.Life;
            const float F = FMath::SmoothStep(0.f, .19f, U) * (1 - FMath::SmoothStep(.47f, 1.f, U));
            const float Sway = S.Position.Y * .071f + S.Position.X * .033f - BurnAge * 4.2f;
            const float T = Age * (7.f + .43f * S.Phase) + S.Phase;
            const float Height = S.Size * F * (1.75f + .47f * FMath::Sin(T) + .24f * FMath::Cos(Sway));
            const FVector Base = S.Position + FVector(0, 0, 1.6);
            const FVector Up = Base + FVector(Height * .27f * FMath::Cos(Sway + T * .43f),
                                               Height * (.43f * FMath::Sin(Sway) + .2f * FMath::Sin(T)), Height);
            const FVector Side = FVector::CrossProduct(FVector::UpVector, Eye - Base).GetSafeNormal();
            Cards.Strip(Base, Up, Side, S.Size * .68f * F, S.Size * .55f * F,
                        FLinearColor(S.Phase / (2 * PI), F, 0, 1));
            // Short-lived tips lift clear of the anchored flame. Their cooling envelope
            // is continuous across a new pulse, even at low frame rates.
            const float Pulse = FMath::Frac(Age * 2.5f + S.Phase / (2 * PI));
            const float Glow = F * FMath::Sin(PI * Pulse);
            const FVector TipBase = Base + (Up - Base) * (.36f + .72f * Pulse)
                + Side * (S.Size * .30f * FMath::Sin(T - 2.6f * Pulse));
            Cards.Strip(TipBase, TipBase + FVector(0, 3 * Pulse, Height * .59f), Side,
                        S.Size * .38f * Glow, S.Size * .29f * Glow,
                        FLinearColor(FMath::Frac(.29f + S.Phase / (2 * PI)), Glow, Pulse, 1));
        }
    }
    Cards.Draw(Particles);
}
void AReplayEffects::RenderSmoke(FVector Eye)
{
    struct FPuff { FVector Center; float Radius, Age, Seed; double DistanceSquared; };
    TArray<FPuff> Puffs;
    for (const FFlameSite& Site : FlameSites)
    {
        // Each selected burning patch sheds a few puffs over its own lifetime.
        if (Site.Phase > 1.9f)
            continue;
        for (int32 I = 0; I < 3; ++I)
        {
            const float Seed = FMath::Frac(Site.Phase * 2.86f + I * .618f);
            const float Birth = Site.Arrival + Site.Life * (.13f + I * .30f + Seed * .09f);
            const float Life = MaxSmokeLife * (.72f + .28f * Seed);
            const float T = BurnAge - Birth;
            if (T <= 0 || T >= Life)
                continue;
            const float U = T / Life;
            const float Eddy = Site.Position.Y * .038f + Site.Position.X * .052f + Birth * 1.4f;
            const FVector Drift((6 * FMath::Sin(Eddy + T * 1.7f) - 4) * T,
                                (6 + 7 * T + 7 * FMath::Cos(Eddy + T)) * T,
                                8 + (33 + 12 * Seed) * T);
            const FVector Center = Site.Position + Drift;
            const float Radius = (8 + 22 * U + 6 * FMath::Sin(PI * U)) * (.8f + .45f * Seed);
            Puffs.Add({Center, Radius, U, Seed, FVector::DistSquared(Eye, Center)});
        }
    }
    Puffs.Sort([](const FPuff& A, const FPuff& B) { return A.DistanceSquared > B.DistanceSquared; });
    FEffectCards Cards;
    for (const FPuff& Puff : Puffs)
    {
        const FVector Look = (Eye - Puff.Center).GetSafeNormal();
        const FVector Right = FVector::CrossProduct(FVector::UpVector, Look).GetSafeNormal();
        const FVector Up = FVector::CrossProduct(Look, Right) * Puff.Radius;
        Cards.Strip(Puff.Center - Up, Puff.Center + Up, Right, Puff.Radius, Puff.Radius,
                    FLinearColor(Puff.Seed, Puff.Age, 0, 1));
    }
    Cards.Draw(Smoke);
}
void AReplayEffects::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    const auto* PC = GetWorld()->GetFirstPlayerController();
    if (!PC || !PC->PlayerCameraManager)
        return;
    const FVector Eye =
        GetActorTransform().InverseTransformPosition(PC->PlayerCameraManager->GetCameraLocation());
    if (bFirework)
    {
        for (FBloom& B : Blooms)
            B.Age += DeltaSeconds;
        Blooms.RemoveAll([](const FBloom& B) { return B.Age > RiseTime + 3.2f; });
        RenderFireworks(Eye);
    }
    if (bOil && BurnAge >= 0 && BurnAge < BurnEnd + MaxSmokeLife)
    {
        BurnAge = FMath::Min(BurnEnd + MaxSmokeLife, BurnAge + DeltaSeconds);
        if (Slick)
            Slick->SetScalarParameterValue(TEXT("BurnAge"), FMath::Min(BurnEnd, BurnAge));
        RenderFlames(Eye);
        RenderSmoke(Eye);
    }
    else if (bOil)
    {
        if (Particles->GetNumSections()) Particles->ClearAllMeshSections();
        if (Smoke->GetNumSections()) Smoke->ClearAllMeshSections();
    }
}
