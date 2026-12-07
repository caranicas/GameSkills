#include "StormStudy.h"
#include "WaterSurfaceGrid.h"
#include "EffectCards.h"
#include "Engine/World.h"

namespace
{
constexpr int32 Grid = 168;
struct FSeaSample
{
    float Height = 0;
    FVector2D Slope = FVector2D::ZeroVector;
    FVector Velocity = FVector::ZeroVector;
    float Crest = 0;
    float Wake = 0;
};

FSeaSample SampleSea(FVector2D P, float Time)
{
    // The long waves follow the two crossing directions used by the ocean exhibit.
    // Each band travels at its gravity-wave phase speed (centimeters and seconds).
    struct FBand
    {
        FVector2D K;
        float Amplitude, Phase;
    };
    static const FBand Bands[] = {{{.0034, .0018}, 101, .8f},
                                  {{-.0014, .0058}, 50, 1.4f},
                                  {{.011, .0042}, 20, -1.2f},
                                  {{.020, -.009}, 7, .4f}};
    FSeaSample Out;
    const float Distance = P.Size();
    for (const FBand& Band : Bands)
    {
        const float K = Band.K.Size();
        const float W = FMath::Sqrt(980.f * K);
        // Fade wavelengths that the progressively coarser horizon grid cannot resolve.
        const float A = Band.Amplitude * (1.f - FMath::SmoothStep(10.f, 32.f, Distance * K));
        const float Phase = FVector2D::DotProduct(P, Band.K) - W * Time + Band.Phase;
        float S, C;
        FMath::SinCos(&S, &C, Phase);
        const float Derivative = A * C * (1.f + .76f * S);
        Out.Height += A * (S + .19f * (2.f * S * S - 1.f));
        Out.Slope += Band.K * Derivative;
        Out.Velocity += FVector(Band.K / K * (A * W * S), -W * Derivative);
        Out.Crest += A * S / 152.f;
        // Offset the foam shoulder from the crest along its direction of travel.
        Out.Wake += A * (.82f * S + .57f * C) / 152.f;
    }
    return Out;
}

struct FPiece
{
    FVector2D Start;
    float Yaw, Length, Beam, Draft, Mass;
};
const FPiece Pieces[] = {{{205, 25}, 69, 260, 94, 19, 390},
                         {{-105, -240}, 37, 173, 40, 13, 96},
                         {{325, 242}, 112, 170, 17, 8, 39},
                         {{-145, 348}, 21, 138, 19, 8, 35},
                         {{460, -198}, 124, 102, 18, 8, 27}};

// The longer grain follows each board through the bent ribs and broken ends.
struct FTimberMesh
{
    TArray<FVector> P, N, Hull;
    TArray<FVector2D> UV;
    TArray<int32> Indices;
    TArray<FLinearColor> Color;
    void Board(FVector Center, FVector Size, FRotator Rot, float Stain, float Split = 0.f)
    {
        FVector Corner[8];
        for (int32 I = 0; I < 8; ++I)
        {
            FVector V((I & 1 ? .5 : -.5) * Size.X, (I & 2 ? .5 : -.5) * Size.Y, (I & 4 ? .5 : -.5) * Size.Z);
            if ((I & 1) && (I & 2))
                V.X -= Split;
            Corner[I] = Center + Rot.RotateVector(V);
            Hull.Add(Corner[I]);
        }
        const int32 Faces[][4] = {{0, 4, 6, 2}, {1, 3, 7, 5}, {0, 1, 5, 4},
                                  {2, 6, 7, 3}, {0, 2, 3, 1}, {4, 5, 7, 6}};
        for (int32 F = 0; F < 6; ++F)
        {
            const auto& Face = Faces[F];
            const FVector Normal =
                FVector::CrossProduct(Corner[Face[1]] - Corner[Face[0]], Corner[Face[3]] - Corner[Face[0]])
                    .GetSafeNormal();
            const int32 First = P.Num();
            for (const int32 J : Face)
            {
                P.Add(Corner[J]);
                N.Add(Normal);
                const FVector L = Rot.UnrotateVector(Corner[J] - Center);
                UV.Emplace(L.X / 45.f + Stain * 7.f, (F < 2 ? L.Y + L.Z : F < 4 ? L.Z : L.Y) / 16.f);
                Color.Emplace(Stain, F == 1 && Split > 0 ? 1.f : 0.f, 0.f, 1.f);
            }
            Indices.Append({First, First + 2, First + 1, First, First + 3, First + 2});
        }
    }
};

void BuildTimbers(UProceduralMeshComponent* Mesh, int32 Index)
{
    FTimberMesh Timber;
    const FPiece& Piece = Pieces[Index];
    if (Index < 2)
    {
        const int32 Count = Index == 0 ? 6 : 3;
        const float Width = Piece.Beam / Count;
        for (int32 I = 0; I < Count; ++I)
        {
            const float V = (I + .5f) / Count - .5f;
            const float L = Piece.Length * (.83f + .15f * FMath::Cos(I * 2.7f));
            Timber.Board(FVector((I % 3 - 1) * 9, V * Piece.Beam, 16 * V * V), FVector(L, Width - 1, 7),
                         FRotator(0, 0, V * 20), .21f + I * .055f, 5 + I * 1.9f);
        }
        for (int32 Rib = 0; Rib < 3; ++Rib)
        {
            const float X = (Rib - 1) * Piece.Length * .30f;
            Timber.Board(FVector(X, 0, 8), FVector(Piece.Beam * .92f, 10, 9), FRotator(0, 90, 0), .16f);
            const float H = Index == 0 ? (Rib == 2 ? 26 : 45) : 20;
            Timber.Board(FVector(X, Piece.Beam * .43f, 10 + H * .45f), FVector(H, 9, 11), FRotator(73, 90, 0),
                         .28f, 4);
        }
        // A surviving painted strake ties the two standing frames together.
        Timber.Board(FVector(-Piece.Length * .14f, Piece.Beam * .53f, Index == 0 ? 39 : 22),
                     FVector(Piece.Length * .54f, 7, 11), FRotator(2, 0, 0), .91f, 9);
        if (Index == 0)
        {
            Timber.Board(FVector(-18, Piece.Beam * .50f, 24), FVector(Piece.Length * .81f, 7, 15),
                         FRotator(1, 0, -15), .37f, 15);
            Timber.Board(FVector(12, -Piece.Beam * .43f, 3), FVector(Piece.Length * .72f, 8, 15),
                         FRotator(2, 0, 18), .63f, 19);
        }
    }
    else
    {
        Timber.Board(FVector::ZeroVector, FVector(Piece.Length, Piece.Beam, 8), FRotator::ZeroRotator, .38f,
                     15);
        Timber.Board(FVector(-Piece.Length * .18f, 0, 5), FVector(8, Piece.Beam, 3), FRotator::ZeroRotator,
                     .84f);
    }
    Mesh->CreateMeshSection_LinearColor(0, Timber.P, Timber.Indices, Timber.N, Timber.UV, Timber.Color, {},
                                        false);
    Mesh->AddCollisionConvexMesh(Timber.Hull);
}
} // namespace

float AStormStudy::SeaHeight(FVector Local) const
{
    return SampleSea(FVector2D(Local), Time).Height;
}

void AStormStudy::DrawSpindrift(FEffectCards& Cards, FVector Eye) const
{
    // Reconstruct short-lived spray from the crest at release, so the wind can
    // carry it off the lip while the wave underneath travels on.
    for (int32 I = 0; I < Drops.Num(); I += 2)
    {
        const FDrop& Seed = Drops[I];
        const float Life = .62f + Seed.Opacity;
        const float Age = FMath::Fmod(Time + Seed.Start.Z * .010f, Life);
        const FSeaSample Wave = SampleSea(FVector2D(Seed.Start), Time - Age);
        if (Wave.Crest < .61f || FMath::Abs(Wave.Slope.X) > .29f)
            continue;
        const float U = Age / Life;
        const FVector P = FVector(Seed.Start.X, Seed.Start.Y, Wave.Height) +
                          FVector(51 * Age, 40 * Age, 6 + Age * (98 - 75 * Age));
        const FVector Look = (Eye - P).GetSafeNormal();
        const FVector Side = FVector::CrossProduct(FVector::UpVector, Look).GetSafeNormal();
        const FVector Up = FVector::CrossProduct(Look, Side);
        const float Size = Seed.Length * (.48f + .75f * U);
        const float Opacity = FMath::Sin(PI * U) * FMath::Clamp((Wave.Crest - .56f) * 1.5f, 0.f, .72f);
        Cards.Strip(P - Up * Size * .45f, P + Up * Size * .45f, Side, Size, Size,
                    FLinearColor(.4f, Seed.Opacity, Opacity, 1));
    }
}

void AStormStudy::BuildSea()
{
    BuildWaterGrid(
        Sea, Grid, Grid, [](float U, float V) { return FVector(OceanGridAxis(U), OceanGridAxis(V), 0); },
        SeaMaterial);
    const auto* Section = Sea->GetProcMeshSection(0);
    for (const auto& Vertex : Section->ProcVertexBuffer)
        SeaPoints.Add(FVector(Vertex.Position));
    SeaNormals.SetNum(SeaPoints.Num());
    SeaSlopes.SetNum(SeaPoints.Num());
    SeaColors.SetNum(SeaPoints.Num());
    for (int32 I = 0; I < UE_ARRAY_COUNT(Pieces); ++I)
    {
        auto* Mesh = NewObject<UProceduralMeshComponent>(this);
        AddInstanceComponent(Mesh);
        Mesh->bUseComplexAsSimpleCollision = false;
        Mesh->SetupAttachment(RootComponent);
        Mesh->SetCollisionProfileName(TEXT("PhysicsActor"));
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->RegisterComponent();
        BuildTimbers(Mesh, I);
        Mesh->SetMaterial(0, WreckMaterial);
        Mesh->SetAngularDamping(.65f);
        Mesh->SetMassOverrideInKg(NAME_None, Pieces[I].Mass, true);
        Wreckage.Add(Mesh);
    }
}

void AStormStudy::ResetWreckage(bool Enabled)
{
    for (int32 I = 0; I < Wreckage.Num(); ++I)
    {
        auto* Mesh = Wreckage[I].Get();
        Mesh->SetSimulatePhysics(false);
        Mesh->SetVisibility(Enabled);
        Mesh->SetCollisionEnabled(Enabled ? ECollisionEnabled::QueryAndPhysics
                                          : ECollisionEnabled::NoCollision);
        if (!Enabled)
            continue;
        const FPiece& Piece = Pieces[I];
        const auto Water = SampleSea(Piece.Start, Time);
        Mesh->SetWorldLocationAndRotation(GetActorLocation() + FVector(Piece.Start, Water.Height + 8),
                                          FRotator(0, Piece.Yaw, 0), false, nullptr,
                                          ETeleportType::TeleportPhysics);
        Mesh->SetSimulatePhysics(true);
        const FVector LocalCOM =
            Mesh->GetComponentTransform().InverseTransformPosition(Mesh->GetCenterOfMass());
        Mesh->SetCenterOfMass(FVector(0, 0, -Piece.Draft * .72f) - LocalCOM + Mesh->BodyInstance.COMNudge);
        Mesh->SetPhysicsLinearVelocity(Water.Velocity * .55);
        Mesh->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
        Mesh->WakeAllRigidBodies();
    }
}

void AStormStudy::AdvanceSea()
{
    for (int32 I = 0; I < SeaPoints.Num(); ++I)
    {
        FVector& P = SeaPoints[I];
        const FSeaSample W = SampleSea(FVector2D(P), Time);
        P.Z = W.Height;
        SeaNormals[I] = FVector(-W.Slope, 1).GetSafeNormal();
        SeaSlopes[I] = W.Slope;
        SeaColors[I] = FLinearColor(FMath::Clamp(.5f + .45f * W.Crest, 0.f, 1.f),
                                    FMath::Clamp(.5f + .45f * W.Wake, 0.f, 1.f), 0, 1);
    }
    // Crest and wake are linear mask data; gamma conversion would whiten the horizon.
    Sea->UpdateMeshSection_LinearColor(0, SeaPoints, SeaNormals, SeaSlopes, SeaColors, {}, false);
    for (int32 I = 0; I < Wreckage.Num(); ++I)
    {
        auto* Mesh = Wreckage[I].Get();
        const FPiece& Piece = Pieces[I];
        // Six wetted points produce their own torque. A dry point exerts no force.
        for (int32 X = -1; X <= 1; ++X)
            for (int32 Side : {-1, 1})
            {
                const FVector P = Mesh->GetComponentTransform().TransformPosition(
                    FVector(X * Piece.Length * .39f, Side * Piece.Beam * .43f, -Piece.Draft * .35f));
                const FVector Local = P - GetActorLocation();
                const auto W = SampleSea(FVector2D(Local), Time);
                const float Immersion =
                    FMath::Clamp(float((W.Height - Local.Z + Piece.Draft) / Piece.Draft), 0.f, 3.5f);
                if (Immersion <= 0)
                    continue;
                const FVector Flow = W.Velocity - Mesh->GetPhysicsLinearVelocityAtPoint(P);
                const float Buoyancy =
                    FMath::Max(0.f, Immersion * 980.f + float(Flow.Z) * 4.2f * FMath::Min(1.f, Immersion));
                const FVector Drag(Flow.X, Flow.Y, 0);
                const FVector Force =
                    FVector(-W.Slope * .35, 1) * Buoyancy + Drag * (1.9f * FMath::Min(1.f, Immersion));
                Mesh->AddForceAtLocation(Force * (Piece.Mass / 6.f), P);
            }
        if (I == 0 && GFrameCounter % 30 == 0)
        {
            const FRotator R = Mesh->GetComponentRotation();
            UE_LOG(LogTemp, Verbose, TEXT("Storm hull time %.2f z %.1f pitch %.1f roll %.1f"), Time,
                   Mesh->GetComponentLocation().Z - GetActorLocation().Z, R.Pitch, R.Roll);
        }
    }
}
