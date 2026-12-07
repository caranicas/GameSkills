#pragma once
#include "GameFramework/Actor.h"
#include "SpringPool.generated.h"

class UProceduralMeshComponent;
class UInstancedStaticMeshComponent;

UCLASS()
class IDEALAB_API ASpringPool : public AActor
{
    GENERATED_BODY()
public:
    ASpringPool();
    void OnConstruction(const FTransform& Transform) override;
    UFUNCTION(CallInEditor, BlueprintCallable) void RebuildSurfaces();
    void BeginPlay() override;
    void Tick(float DeltaSeconds) override;
    void SetRunning(bool Run);
    UFUNCTION(BlueprintCallable) void ToggleFlow();
    UFUNCTION(BlueprintCallable) void PoolReadings();

    UPROPERTY(EditAnywhere, Category="Water") TObjectPtr<UMaterialInterface> SurfaceMaterial;
    UPROPERTY(EditAnywhere, Category="Water") TObjectPtr<UMaterialInterface> StreamMaterial;
    UPROPERTY(EditAnywhere, Category="Plants") TObjectPtr<UMaterialInterface> LeafMaterial;
private:
    struct FParcel {FVector P,V; float Age = 0.f;};
    static constexpr int32 NX=69;
    static constexpr int32 NY=87;
    static constexpr float Cell=4.5f;
    static constexpr float Step=1.f/100.f;
    UPROPERTY() TObjectPtr<UProceduralMeshComponent> Surface;
    UPROPERTY() TObjectPtr<UInstancedStaticMeshComponent> Stream;
    UPROPERTY() TObjectPtr<UProceduralMeshComponent> FallingSheet;
    UPROPERTY() TArray<TObjectPtr<UProceduralMeshComponent>> Pads;
    TArray<FParcel> Parcels;
    TArray<float> Heights,Speeds;
    TArray<FVector> Positions,Normals;
    TArray<FVector2D> PadXY,PadVelocity;
    FRandomStream Random{71};
    float Bank=0, SpawnBank=0, Clock=0;
    int32 ImpactCount=0;
    uint32 RenderedSheetBands = 0;
    bool bFlow=true;
    void Advance();
    void Splash(FVector P,float Strength);
    float Sample(FVector2D P) const;
    void RenderWater();
    void RenderStream();
};
