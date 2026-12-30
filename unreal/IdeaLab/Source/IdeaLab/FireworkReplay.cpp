#include "ReplayEffects.h"
#include "EffectCards.h"
#include "Components/InputComponent.h"
#include "Components/PointLightComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

namespace
{
constexpr float RiseTime = 1.15f;
constexpr float Duration = 8.f;
constexpr float WaterHeight = 1.5f;
constexpr float ReflectionHeight = WaterHeight + 1.1f;
constexpr float WaterExtent = 1580.f;
constexpr int32 ShellCount = 2;

FVector Rise(float Age)
{
    const float U = FMath::Clamp(Age / RiseTime, 0.f, 1.f);
    return FVector(6 * U, 11 * U + 1.7f * FMath::Sin(U * 8), 9 + 337 * U * (1.48f - .48f * U));
}

FVector Flight(FVector Velocity, float T, float Drag, float Gravity)
{
    // The integrated path for linear drag and constant gravity, in centimeters.
    const float Travel = (1.f - FMath::Exp(-Drag * T)) / Drag;
    return Velocity * Travel + FVector(0, 4 * T * T, -(Gravity / Drag) * (T - Travel));
}

float Flash(float Age)
{
    return Age < 0.f ? 0.f : FMath::SmoothStep(0.f, .035f, Age) * FMath::Exp(-6.f * Age);
}
} // namespace

void AReplayEffects::InitializeFirework()
{
    auto AddMesh = [this](const TCHAR* Name)
    {
        auto* Mesh = NewObject<UProceduralMeshComponent>(this, Name);
        Mesh->SetupAttachment(RootComponent);
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->SetCastShadow(false);
        Mesh->RegisterComponent();
        return Mesh;
    };
    FireworkSmoke = AddMesh(TEXT("Firework smoke"));
    FireworkWater = AddMesh(TEXT("Firework water"));
    Reflection = AddMesh(TEXT("Firework reflection"));
    FireworkSmoke->SetMaterial(0, FireworkSmokeMaterial);
    FireworkWater->SetMaterial(0, FireworkWaterMaterial);
    Reflection->SetMaterial(0, SparkMaterial);
    FireworkSmoke->TranslucencySortPriority = -1;
    const TArray<FVector> Points{
        {-WaterExtent, -WaterExtent, WaterHeight}, {WaterExtent, -WaterExtent, WaterHeight},
        {WaterExtent, WaterExtent, WaterHeight}, {-WaterExtent, WaterExtent, WaterHeight}};
    FireworkWater->CreateMeshSection_LinearColor(0, Points, {0, 2, 1, 0, 3, 2},
        {FVector::UpVector, FVector::UpVector, FVector::UpVector, FVector::UpVector},
        {{0, 0}, {1, 0}, {1, 1}, {0, 1}}, {}, {}, false);
    WaterSurface = FireworkWater->CreateDynamicMaterialInstance(0);
    for (int32 Index = 0; Index < ShellCount; ++Index)
    {
        auto* Light = NewObject<UPointLightComponent>(this);
        Light->SetupAttachment(RootComponent);
        Light->SetIntensityUnits(ELightUnits::Unitless);
        Light->SetAttenuationRadius(720.f);
        Light->SetLightColor(FLinearColor(1.f, .55f, .22f));
        Light->SetCastShadows(false);
        Light->SetVisibility(false);
        Light->RegisterComponent();
        BurstLights.Add(Light);
    }

    // The exhibit still owns view selection and Space. These keys are installed only in view 5.
    InputComponent = NewObject<UInputComponent>(this);
    InputComponent->RegisterComponent();
    const auto Bind = [this](const FKey& Key, auto Method, auto Value)
    {
        FInputKeyBinding Binding(FInputChord(Key), IE_Pressed);
        Binding.KeyDelegate.GetDelegateForManualSet().BindUObject(this, Method, Value);
        InputComponent->KeyBindings.Add(MoveTemp(Binding));
    };
    Bind(EKeys::Z, &AReplayEffects::SetShell, EShell::Willow);
    Bind(EKeys::X, &AReplayEffects::SetShell, EShell::Chrysanthemum);
    Bind(EKeys::C, &AReplayEffects::SetShell, EShell::Ring);
    InputComponent->BindKey(EKeys::P, IE_Pressed, this, &AReplayEffects::TogglePause);
    InputComponent->BindKey(EKeys::S, IE_Pressed, this, &AReplayEffects::ToggleSlow);
    Bind(EKeys::LeftBracket, &AReplayEffects::StepFirework, -.125f);
    Bind(EKeys::RightBracket, &AReplayEffects::StepFirework, .125f);
    Bind(EKeys::Home, &AReplayEffects::SeekFirework, 0.f);
    Bind(EKeys::End, &AReplayEffects::SeekFirework, Duration);
    Bind(EKeys::T, &AReplayEffects::ToggleLayer, ELayer::Trails);
    Bind(EKeys::G, &AReplayEffects::ToggleLayer, ELayer::Glitter);
    Bind(EKeys::B, &AReplayEffects::ToggleLayer, ELayer::Crackle);
    Bind(EKeys::M, &AReplayEffects::ToggleLayer, ELayer::Smoke);
    Bind(EKeys::I, &AReplayEffects::ToggleLayer, ELayer::Light);
    Bind(EKeys::V, &AReplayEffects::ToggleLayer, ELayer::Reflection);
    InputComponent->BindKey(EKeys::H, IE_Pressed, this, &AReplayEffects::ToggleFireworkHint);
}

void AReplayEffects::ResetFirework()
{
    Blooms.Reset();
    FireworkTime = 0.f;
    bPaused = false;
    bSlow = false;
    bShowFireworkHint = true;
    Layers.Init(true, static_cast<int32>(ELayer::Count));
    if (FireworkSmoke)
        FireworkSmoke->ClearAllMeshSections();
    if (Reflection)
        Reflection->ClearAllMeshSections();
    for (UPointLightComponent* Light : BurstLights)
        Light->SetVisibility(false);
}

void AReplayEffects::SetShell(EShell Pattern)
{
    Shell = Pattern;
    StartFirework();
}

void AReplayEffects::StartFirework()
{
    Blooms.Reset();
    FireworkTime = 0.f;
    bPaused = false;
    FRandomStream Random(725 + static_cast<int32>(Shell) * 103);
    constexpr int32 Counts[] = {124, 156, 92};
    for (int32 Index = 0; Index < ShellCount; ++Index)
    {
        FBloom& Bloom = Blooms.AddDefaulted_GetRef();
        Bloom.Origin = Index == 0 ? FVector(0, -60, 0) : FVector(-25, 98, -4);
        Bloom.LaunchTime = Index * 2.15f;
        Bloom.Scale = Index == 0 ? 1.f : .70f;
        const int32 Count = FMath::RoundToInt(Counts[static_cast<int32>(Shell)] * Bloom.Scale);
        const float Rotation = Random.FRandRange(0.f, 2 * PI);
        const FRotator RingTilt(Index ? -31.f : 22.f, Index ? -19.f : 26.f, 0);
        for (int32 I = 0; I < Count; ++I)
        {
            const float Z = 1.f - 2.f * (I + .5f) / Count;
            const float Radius = FMath::Sqrt(1.f - Z * Z);
            const float Angle = Rotation + I * (Shell == EShell::Ring ? 2 * PI / Count : 2.399963f)
                + Random.FRandRange(-.024f, .024f);
            const float Sine = FMath::Sin(Angle), Cosine = FMath::Cos(Angle);
            FVector Direction = Shell == EShell::Ring
                ? RingTilt.RotateVector(FVector(Random.FRandRange(-.018f, .018f), Cosine, Sine))
                : FVector(Radius * Cosine, Radius * Sine, Z);
            if (Shell == EShell::Willow)
                Direction.Z = .69 * Direction.Z + .17;
            const float Speed = Shell == EShell::Chrysanthemum ? 335.f : 285.f;
            const float Spread = Shell == EShell::Ring ? .026f : .16f;
            const float Life = Shell == EShell::Willow ? 3.8f : Shell == EShell::Ring ? 1.45f : 2.1f;
            Bloom.Stars.Add({Direction * Speed * Bloom.Scale * Random.FRandRange(1 - Spread, 1 + Spread),
                float(Life * Random.FRandRange(.8f, 1.12f)), float(Random.FRandRange(0.f, 2 * PI)),
                float(Random.FRandRange(.7f, 1.26f)), Random.VRand() * Random.FRandRange(38.f, 72.f)});
        }

        const FVector Center = Bloom.Origin + Rise(RiseTime) * Bloom.Scale;
        for (int32 I = 0; I < 23; ++I)
        {
            const bool bLaunchPuff = I < 8;
            const float Phase = Random.FRand();
            const float Birth = bLaunchPuff ? (I + .3f) * RiseTime / 8 : RiseTime + .023f * (I - 8);
            const FVector Origin = bLaunchPuff ? Bloom.Origin + Rise(Birth) * Bloom.Scale : Center;
            Bloom.Puffs.Add({Origin, Random.VRand() * (bLaunchPuff ? 13.f : 50.f),
                Bloom.LaunchTime + Birth, float(Random.FRandRange(2.9f, 4.3f)), Phase,
                (bLaunchPuff ? 11.f : 22.f) * (.85f + .35f * Phase)});
        }
    }
}

bool AReplayEffects::Shows(ELayer Layer) const
{
    return Layers[static_cast<int32>(Layer)];
}

void AReplayEffects::ToggleLayer(ELayer Layer)
{
    const int32 Index = static_cast<int32>(Layer);
    Layers[Index] = !Layers[Index];
}

void AReplayEffects::TogglePause()
{
    bPaused = !bPaused;
}

void AReplayEffects::ToggleSlow()
{
    bSlow = !bSlow;
}

void AReplayEffects::ToggleFireworkHint()
{
    bShowFireworkHint = !bShowFireworkHint;
}

void AReplayEffects::SeekFirework(float Time)
{
    bPaused = true;
    FireworkTime = FMath::Clamp(Time, 0.f, Duration);
}

void AReplayEffects::StepFirework(float Amount)
{
    SeekFirework(FireworkTime + Amount);
}

FText AReplayEffects::FireworkHint() const
{
    constexpr const TCHAR* Names[] = {TEXT("Willow"), TEXT("Chrysanthemum"), TEXT("Ring")};
    return FText::FromString(FString::Printf(
        TEXT("%s    %.3f / %.0f s%s\nSpace  Replay    Z  Willow    X  Chrysanthemum    C  Ring    P  Pause    S  Slow    [ ]  Step"),
        Names[static_cast<int32>(Shell)], FireworkTime, Duration, bPaused ? TEXT("  Paused") : bSlow ? TEXT("  0.25x") : TEXT("")));
}

void AReplayEffects::RenderFireworks(FVector Eye, float DeltaSeconds)
{
    if (!bPaused && !Blooms.IsEmpty())
        FireworkTime = FMath::Min(Duration, FireworkTime + DeltaSeconds * (bSlow ? .25f : 1.f));

    const bool bLights = Shows(ELayer::Light);
    const bool bReflect = Shows(ELayer::Reflection);
    const bool bTrails = Shows(ELayer::Trails);
    FEffectCards Sparks, Glints, Haze;
    TArray<FVector, TInlineAllocator<ShellCount>> Centers;
    TArray<float, TInlineAllocator<ShellCount>> Flashes;
    for (int32 Index = 0; Index < Blooms.Num(); ++Index)
    {
        const FBloom& Bloom = Blooms[Index];
        const float Age = FireworkTime - Bloom.LaunchTime - RiseTime;
        Centers.Add(Bloom.Origin + Rise(RiseTime) * Bloom.Scale);
        Flashes.Add(Flash(Age) * Bloom.Scale);
        auto* Light = BurstLights[Index].Get();
        Light->SetRelativeLocation(Centers.Last());
        Light->SetIntensity(4300.f * Flashes.Last());
        Light->SetVisibility(bLights && Flashes.Last() > .001f);
    }

    if (WaterSurface)
    {
        WaterSurface->SetScalarParameterValue(TEXT("ReplayTime"), FireworkTime);
        const FName BurstParameters[] = {TEXT("BurstA"), TEXT("BurstB")};
        for (int32 Index = 0; Index < ShellCount; ++Index)
        {
            const FVector Center = Centers.IsValidIndex(Index) ? Centers[Index] : FVector::ZeroVector;
            const float FlashLevel = bLights && Flashes.IsValidIndex(Index) ? Flashes[Index] : 0.f;
            WaterSurface->SetVectorParameterValue(BurstParameters[Index], FLinearColor(
                .5f + Center.X / (2.f * WaterExtent), .5f + Center.Y / (2.f * WaterExtent), FlashLevel, 0));
        }
    }

    auto Streak = [&](FVector A, FVector B, float Width, FLinearColor Color, bool bGlint)
    {
        const FVector Side = FVector::CrossProduct(B - A, Eye - A).GetSafeNormal();
        Sparks.Strip(A, B, Side, Width * .58f, Width, Color);
        if (!bReflect || !bGlint || B.Z <= WaterHeight || Eye.Z <= WaterHeight)
            return;
        const float Depth = (Eye.Z - WaterHeight) / (Eye.Z + B.Z - 2 * WaterHeight);
        FVector P = Eye + (B - Eye) * Depth;
        if (FMath::Abs(P.X) > WaterExtent - 30 || FMath::Abs(P.Y) > WaterExtent - 30)
            return;
        P.Z = ReflectionHeight;
        const FVector Forward = (P - FVector(Eye.X, Eye.Y, ReflectionHeight)).GetSafeNormal();
        const FVector Across = FVector::CrossProduct(Forward, FVector::UpVector);
        const float Wave = FMath::Sin(P.X * .25f + P.Y * .074f + FireworkTime * 5.4f)
            + .42f * FMath::Sin(P.X * .41f - P.Y * .16f - FireworkTime * 4.2f);
        P += Across * (Wave * 7.f);
        const float Length = 1.5f + 2.2f * FMath::Abs(Wave);
        Color.A *= (.19f + .20f * FMath::Abs(Wave)) * FMath::SmoothStep(0.0, 30.0, B.Z);
        Glints.Strip(P - Forward * Length, P + Forward * Length, Across, Width * 3.f, Width * 3.6f, Color);
    };

    const float Drag = Shell == EShell::Willow ? 1.55f : 1.24f;
    const float Gravity = Shell == EShell::Ring ? 31.f : 142.f;
    for (int32 Index = 0; Index < Blooms.Num(); ++Index)
    {
        const FBloom& Bloom = Blooms[Index];
        const float FlightAge = FireworkTime - Bloom.LaunchTime;
        for (int32 K = 0; K < 24; ++K)
        {
            const float T = FlightAge - K * .019f;
            if (T <= 0 || T > RiseTime)
                continue;
            const float F = 1.f - K / 24.f;
            const FVector Tip = Bloom.Origin + Rise(T) * Bloom.Scale;
            Streak(Tip - FVector(0, 0, 3 + F * 5), Tip, .43f + F * 1.16f,
                FLinearColor(1, .32f + .48f * F, .09f + .22f * F, F * F), K % 3 == 0);
        }
        const float Age = FlightAge - RiseTime;
        if (Age <= 0.f || Age > 4.9f)
            continue;

        const FVector Center = Centers[Index];
        if (const float Pulse = Flashes[Index]; Pulse > .02f)
            Streak(Center - FVector(0, 0, 7 * Pulse), Center + FVector(0, 0, 7 * Pulse),
                9 * Pulse, FLinearColor(1, .93f, .74f, Pulse), true);

        const float Tail = Shell == EShell::Willow ? .39f + .22f * FMath::Min(Age, 1.f)
            : Shell == EShell::Ring ? .13f : .29f;
        const int32 Samples = bTrails ? 9 : 1;
        for (int32 Star = 0; Star < Bloom.Stars.Num(); ++Star)
        {
            const FStar& Spark = Bloom.Stars[Star];
            for (int32 K = 0; K < Samples; ++K)
            {
                const float End = Age - Tail * K / Samples;
                if (End <= 0 || End >= Spark.Life)
                    continue;
                const float Span = bTrails ? Tail / Samples : .014f;
                const float Start = FMath::Max(0.f, End - Span);
                const FVector A = Center + Flight(Spark.Velocity, Start, Drag, Gravity);
                const FVector B = Center + Flight(Spark.Velocity, End, Drag, Gravity);
                if (B.Z <= WaterHeight)
                    continue;
                const float Heat = 1.f - FMath::SmoothStep(.08f, 1.f, End / Spark.Life);
                const float Weight = 1.f - K / float(Samples);
                const float Alpha = Heat * FMath::Square(Weight);
                const FLinearColor Gold(1.f, .25f + .61f * Heat, .035f + .43f * FMath::Square(Heat), Alpha);
                Streak(A, B, Spark.Width * (.48f + .72f * Weight), Gold, K % 3 == 0 && Star % 2 == 0);

                if (K > 1 && Star % 2 == 0 && Shows(ELayer::Glitter))
                {
                    const float Glimmer = FMath::Pow(.5f + .5f * FMath::Cos(End * 39 + Spark.Phase + K * 1.91f), 10.f);
                    if (Glimmer > .23f)
                    {
                        const FVector Grain = B - FVector(0, 0, K * 1.7f);
                        Streak(Grain - FVector(0, 0, 2), Grain, .90f,
                            FLinearColor(1, .82f, .40f, Glimmer * Alpha), false);
                    }
                }
            }

            if (Shell != EShell::Ring && Star % 3 == 0 && Shows(ELayer::Crackle))
            {
                const float Birth = Spark.Life * (.68f + .027f * Spark.Phase);
                for (int32 Chip = 0; Chip < 3; ++Chip)
                {
                    const float T = Age - Birth - Chip * .046f;
                    if (T <= 0 || T >= .115f)
                        continue;
                    const FVector Origin = Center + Flight(Spark.Velocity, Birth, Drag, Gravity);
                    const FVector Tip = Origin + Spark.CrackleVelocity.RotateAngleAxis(Chip * 117.f, FVector::UpVector) * T;
                    const float Ember = FMath::Sin(PI * T / .115f);
                    Streak(Origin + (Tip - Origin) * .67, Tip, .93f,
                        FLinearColor(1, .88f, .51f, Ember), false);
                }
            }
        }
    }

    if (Shows(ELayer::Smoke))
    {
        struct FVisiblePuff { FVector Position; float Radius; FLinearColor Color; double Distance; };
        TArray<FVisiblePuff> Puffs;
        for (const FBloom& Bloom : Blooms)
        {
            for (const FPuff& Puff : Bloom.Puffs)
            {
                const float Age = FireworkTime - Puff.Birth;
                if (Age <= 0 || Age >= Puff.Life)
                    continue;
                const float U = Age / Puff.Life;
                const FVector Position = Puff.Origin + Puff.Velocity * ((1.f - FMath::Exp(-1.7f * Age)) / 1.7f)
                    + FVector(6 * FMath::Sin(Age + Puff.Phase * 6) * U, 31 * Age, 10 * Age);
                float Light = 0.f;
                if (bLights)
                    for (int32 Index = 0; Index < Flashes.Num(); ++Index)
                        Light += Flashes[Index] / (1.f + FVector::DistSquared(Centers[Index], Position) / 12500.f);
                const float Opacity = FMath::SmoothStep(0.f, .14f, U) * (1.f - FMath::SmoothStep(.22f, 1.f, U));
                Puffs.Add({Position, Puff.Size * (.75f + 1.8f * U),
                    FLinearColor(Puff.Phase, U, FMath::Clamp(Light * 1.8f, 0.f, 1.f), Opacity),
                    FVector::DistSquared(Position, Eye)});
            }
        }
        Puffs.Sort([](const FVisiblePuff& A, const FVisiblePuff& B) { return A.Distance > B.Distance; });
        for (const FVisiblePuff& Puff : Puffs)
        {
            const FVector Look = (Eye - Puff.Position).GetSafeNormal();
            const FVector Right = FVector::CrossProduct(FVector::UpVector, Look).GetSafeNormal();
            const FVector Up = FVector::CrossProduct(Look, Right) * Puff.Radius;
            Haze.Strip(Puff.Position - Up, Puff.Position + Up, Right, Puff.Radius, Puff.Radius, Puff.Color);
        }
    }

    Haze.Draw(FireworkSmoke);
    Glints.Draw(Reflection, /*bSRGBConversion=*/true);
    Sparks.Draw(Particles, /*bSRGBConversion=*/true);
}
