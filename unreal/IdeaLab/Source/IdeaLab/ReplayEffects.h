#pragma once

#include "GameFramework/Actor.h"
#include "ReplayEffects.generated.h"

class UProceduralMeshComponent;
class UMaterialInstanceDynamic;
class SWidget;
class UPointLightComponent;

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
    enum class EShell : uint8 { Willow, Chrysanthemum, Ring };
    enum class ELayer : uint8 { Trails, Glitter, Crackle, Smoke, Light, Reflection, Count };
    struct FStar
    {
        FVector Velocity;
        float Life, Phase, Width;
        FVector CrackleVelocity;
    };
    struct FPuff
    {
        FVector Origin, Velocity;
        float Birth, Life, Phase, Size;
    };
    struct FBloom
    {
        FVector Origin;
        float LaunchTime, Scale;
        TArray<FStar> Stars;
        TArray<FPuff> Puffs;
    };
    struct FFlameSite { FVector Position; float Arrival, Phase, Size, Life; };
    UPROPERTY() TObjectPtr<UProceduralMeshComponent> Particles;
    UPROPERTY() TObjectPtr<UProceduralMeshComponent> Water;
    UPROPERTY() TObjectPtr<UProceduralMeshComponent> Smoke;
    UPROPERTY(Transient) TObjectPtr<UMaterialInstanceDynamic> Slick;
    UPROPERTY() TObjectPtr<UMaterialInterface> FireworkSmokeMaterial;
    UPROPERTY() TObjectPtr<UMaterialInterface> FireworkWaterMaterial;
    UPROPERTY(Transient) TObjectPtr<UProceduralMeshComponent> FireworkSmoke;
    UPROPERTY(Transient) TObjectPtr<UProceduralMeshComponent> FireworkWater;
    UPROPERTY(Transient) TObjectPtr<UProceduralMeshComponent> Reflection;
    UPROPERTY(Transient) TObjectPtr<UMaterialInstanceDynamic> WaterSurface;
    UPROPERTY(Transient) TArray<TObjectPtr<UPointLightComponent>> BurstLights;
    TArray<FBloom> Blooms;
    TArray<FFlameSite> FlameSites;
    TSharedPtr<SWidget> Hint;
    EShell Shell = EShell::Willow;
    TBitArray<> Layers;
    float FireworkTime = 0.f;
    bool bPaused = false;
    bool bSlow = false;
    bool bShowFireworkHint = true;

    void InitializeFirework();
    void ResetFirework();
    void SetShell(EShell Pattern);
    void StartFirework();
    void ToggleLayer(ELayer Layer);
    bool Shows(ELayer Layer) const;
    void TogglePause();
    void ToggleSlow();
    void ToggleFireworkHint();
    void SeekFirework(float Time);
    void StepFirework(float Amount);
    FText FireworkHint() const;
    float BurnAge = -1.f;
    float BurnEnd = 0.f;
    bool bFirework = false, bOil = false;
    void BuildPool();
    void RenderFireworks(FVector Eye, float DeltaSeconds);
    void RenderFlames(FVector Eye);
    void RenderSmoke(FVector Eye);
};
