#pragma once

#include "GameFramework/Actor.h"
#include "StormStudy.generated.h"

class UAudioComponent;
class UMaterialInstanceDynamic;
class UPointLightComponent;
class UProceduralMeshComponent;
class USoundWave;
struct FEffectCards;

UCLASS()
class IDEALAB_API AStormStudy : public AActor
{
    GENERATED_BODY()
public:
    AStormStudy();
    void BeginPlay() override;
    void Tick(float DeltaSeconds) override;
    void SetRunning(bool Enabled);
    void Strike();

    UPROPERTY(EditAnywhere, Category="Storm") TObjectPtr<UMaterialInterface> CloudMaterial;
    UPROPERTY(EditAnywhere, Category="Storm") TObjectPtr<UMaterialInterface> SeaMaterial;
    UPROPERTY(EditAnywhere, Category="Storm") TObjectPtr<UMaterialInterface> WreckMaterial;
    UPROPERTY(EditAnywhere, Category="Storm") TObjectPtr<UMaterialInterface> StreakMaterial;
    UPROPERTY(EditAnywhere, Category="Storm") TObjectPtr<USoundWave> RainLoop;
    UPROPERTY(EditAnywhere, Category="Storm") TObjectPtr<USoundWave> Thunder;

private:
    struct FSegment { FVector A, B; float Width, Start, Strength; };
    struct FDrop { FVector Start; float Speed, Length, Width, Opacity; };
    UPROPERTY() TObjectPtr<UStaticMeshComponent> Sky;
    UPROPERTY() TObjectPtr<UProceduralMeshComponent> Sea;
    UPROPERTY() TArray<TObjectPtr<UProceduralMeshComponent>> Wreckage;
    UPROPERTY() TObjectPtr<UProceduralMeshComponent> Weather;
    UPROPERTY() TObjectPtr<UPointLightComponent> FlashLight;
    UPROPERTY() TObjectPtr<UAudioComponent> RainAudio;
    UPROPERTY() TObjectPtr<UAudioComponent> ThunderAudio;
    UPROPERTY(Transient) TObjectPtr<UMaterialInstanceDynamic> Clouds;
    UPROPERTY(Transient) TObjectPtr<UMaterialInstanceDynamic> SeaSurface;
    TArray<FVector> SeaPoints, SeaNormals;
    TArray<FVector2D> SeaSlopes;
    TArray<FLinearColor> SeaColors;
    void BuildSea();
    void AdvanceSea();
    void DrawSpindrift(FEffectCards& Cards, FVector Eye) const;
    void ResetWreckage(bool Enabled);
    float SeaHeight(FVector Local) const;
    TArray<FDrop> Drops;
    TArray<FSegment> Channel;
    FRandomStream Random{3417};
    float Time = 0, LastStrike = -10, NextStrike = 0;
    bool bRunning = false, bThunderPending = false;
    void TraceBranch(FVector A, FVector B, float Width, float Start, float End, int32 Depth, float Strength);
};
