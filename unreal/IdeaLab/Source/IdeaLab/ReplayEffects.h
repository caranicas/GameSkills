#pragma once

#include "GameFramework/Actor.h"
#include "ReplayEffects.generated.h"

class UProceduralMeshComponent;
class UMaterialInstanceDynamic;
class SWidget;

UCLASS()
class IDEALAB_API AReplayEffects : public AActor
{
    GENERATED_BODY()
public:
    AReplayEffects();
    void BeginPlay() override;
    void EndPlay(const EEndPlayReason::Type Reason) override;
    void Tick(float DeltaSeconds) override;
    void SelectStudy(bool Firework, bool Oil);
    void Replay();

    UPROPERTY(EditAnywhere, Category="Materials") TObjectPtr<UMaterialInterface> SparkMaterial;
    UPROPERTY(EditAnywhere, Category="Materials") TObjectPtr<UMaterialInterface> SlickMaterial;
    UPROPERTY(EditAnywhere, Category="Materials") TObjectPtr<UMaterialInterface> FlameMaterial;
    UPROPERTY(EditAnywhere, Category="Materials") TObjectPtr<UMaterialInterface> SmokeMaterial;

private:
    struct FStar { FVector Velocity; float Life, Phase, Width; };
    struct FBloom { float Age = 0.f; FVector Origin; TArray<FStar> Stars; };
    struct FFlameSite { FVector Position; float Arrival, Phase, Size, Life; };
    UPROPERTY() TObjectPtr<UProceduralMeshComponent> Particles;
    UPROPERTY() TObjectPtr<UProceduralMeshComponent> Water;
    UPROPERTY() TObjectPtr<UProceduralMeshComponent> Smoke;
    UPROPERTY(Transient) TObjectPtr<UMaterialInstanceDynamic> Slick;
    TArray<FBloom> Blooms;
    TArray<FFlameSite> FlameSites;
    TSharedPtr<SWidget> Hint;
    FRandomStream Random{725};
    float BurnAge = -1.f;
    float BurnEnd = 0.f;
    bool bFirework = false, bOil = false;
    void BuildPool();
    void RenderFireworks(FVector Eye);
    void RenderFlames(FVector Eye);
    void RenderSmoke(FVector Eye);
};
