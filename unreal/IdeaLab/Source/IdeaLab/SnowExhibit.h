#pragma once

#include "Engine/EngineBaseTypes.h"
#include "GameFramework/Actor.h"
#include "SnowExhibit.generated.h"

class UCameraComponent;
class UMaterialInstanceDynamic;
class UProceduralMeshComponent;
class UStaticMeshComponent;

UCLASS()
class ASnowExhibit : public AActor
{
    GENERATED_BODY()

public:
    ASnowExhibit();
    void SetView(bool bEnabled, bool bWeatherView = false);

private:
    void BeginPlay() override;
    void Tick(float DeltaSeconds) override;

    enum class ELayer : uint8
    {
        Drifts,
        Tracks,
        Refill,
        Accumulation,
        Powder,
        Flakes,
        Spindrift,
        Grains,
        Glints,
        EdgeLight,
        SkyTint,
        Halo,
        Count
    };

    struct FCell
    {
        float Drift = 0;
        float Cut = 0;
        float Rim = 0;
        float Packed = 0;
    };

    struct FParticle
    {
        FVector Position;
        FVector Velocity;
        float Age;
        float Lifetime = 0;
        float Size;
    };

    UPROPERTY() TObjectPtr<UCameraComponent> Camera;
    UPROPERTY() TObjectPtr<UProceduralMeshComponent> Terrain;
    UPROPERTY() TObjectPtr<UProceduralMeshComponent> Air;
    UPROPERTY() TObjectPtr<UStaticMeshComponent> Sky;
    UPROPERTY() TObjectPtr<UStaticMeshComponent> Ball;
    UPROPERTY() TObjectPtr<UStaticMeshComponent> BallCap;
    UPROPERTY() TArray<TObjectPtr<UStaticMeshComponent>> BoughCaps;
    UPROPERTY() TObjectPtr<UMaterialInstanceDynamic> TerrainMaterial;
    UPROPERTY() TObjectPtr<UMaterialInstanceDynamic> SkyMaterial;
    UPROPERTY() TObjectPtr<UMaterialInstanceDynamic> BallMaterial;
    UPROPERTY() TObjectPtr<UMaterialInstanceDynamic> WoodMaterial;
    UPROPERTY() TObjectPtr<UMaterialInstanceDynamic> CapMaterial;

    TArray<FCell> Cells;
    TArray<FVector> Vertices;
    TArray<FVector> Normals;
    TArray<FLinearColor> Colors;
    TArray<FParticle> Flakes;
    TArray<FParticle> Powder;
    TArray<FParticle> Streams;
    TArray<FVector> CapPositions;
    TArray<FVector> CapSizes;
    FRandomStream Random{1851};
    FVector2D BallPosition;
    FVector2D BallVelocity = FVector2D::ZeroVector;
    FVector2D LastStep;
    FQuat BallRotation = FQuat::Identity;
    uint16 Layers = (1 << uint8(ELayer::Count)) - 1;
    int32 Weather = 0;
    int32 AirVertexCount = 0;
    EMouseCaptureMode PreviousCaptureMode = EMouseCaptureMode::CapturePermanently;
    float Wind = 0.16f;
    float Density = 0.22f;
    float TargetWind = Wind;
    float TargetDensity = Density;
    float Orbit = 0;
    float SurfaceClock = 0;
    float BallLoad = 0;
    float BranchLoad = 0.86f;
    float StepSide = 1;
    float PowderClock = 0;
    float WalkClock = 0;
    int32 WalkStep = 0;
    bool bActive = false;
    bool bWeather = false;
    bool bSurfaceDirty = true;
    bool bBoughHit = false;
    bool bDragging = false;
    bool bPreviousCursor = false;

    bool Has(ELayer Layer) const { return (Layers & (1 << uint8(Layer))) != 0; }
    void BuildTerrain();
    void BuildProps();
    void SetPreset(int32 Index);
    void UpdateCamera(float DeltaSeconds);
    void ReadControls();
    void UpdateSurface(float Seconds);
    float HeightAt(FVector2D Position) const;
    float CellHeight(int32 Index) const;
    void Stamp(FVector2D Center, FVector2D Forward, FVector2D Radii, float Strength);
    void RollBall(float Seconds);
    void ThrowBall();
    void ClearSnow();
    void ShedSnow();
    void UpdateAccumulation(float Seconds);
    void Burst(FVector Point, int32 Count, float Energy);
    void UpdateAir(float Seconds);
};
