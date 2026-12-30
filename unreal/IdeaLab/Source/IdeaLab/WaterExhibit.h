#pragma once

#include "GameFramework/Actor.h"
#include "WaterExhibit.generated.h"

class ACameraActor;
class ADirectionalLight;
class ASpringPool;
class AReplayEffects;
class AStormStudy;
class ARainPuddleStudy;
class ASnowExhibit;
class UNiagaraComponent;
class UNiagaraSystem;
class UProceduralMeshComponent;
class UMaterialParameterCollection;
class UMaterialInstanceDynamic;
class UPointLightComponent;

UCLASS()
class IDEALAB_API AWaterExhibit : public AActor
{
    GENERATED_BODY()
public:
    AWaterExhibit();
    void OnConstruction(const FTransform& Transform) override;
    UFUNCTION(CallInEditor, BlueprintCallable) void RebuildSurfaces();
    void BeginPlay() override;
    void Tick(float DeltaSeconds) override;

    UPROPERTY(EditAnywhere, Category="Surfaces") TObjectPtr<UMaterialInterface> SeaMaterial;
    UPROPERTY(EditAnywhere, Category="Surfaces") TObjectPtr<UMaterialInterface> FallMaterial;
    UPROPERTY(EditAnywhere, Category="Surfaces") TObjectPtr<UMaterialInterface> LavaMaterial;
    UPROPERTY(EditAnywhere, Category="Emitters") TObjectPtr<UNiagaraSystem> SteamSystem;
    UPROPERTY(EditAnywhere, Category="Emitters") TObjectPtr<UNiagaraSystem> SpraySystem;
    UPROPERTY(EditAnywhere, Category="Emitters") TObjectPtr<UNiagaraSystem> SmokeSystem;
    UPROPERTY(EditInstanceOnly, Category="Lighting") TObjectPtr<ADirectionalLight> KeyLight;
    UPROPERTY(EditAnywhere, Category="Lighting") TObjectPtr<UMaterialParameterCollection> SprayParameters;
    UPROPERTY(EditInstanceOnly, Category="Views") TObjectPtr<ACameraActor> OriginalCamera;
    UPROPERTY(EditInstanceOnly, Category="Views") TObjectPtr<ASpringPool> Pool;
    UPROPERTY(EditInstanceOnly, Category="Views") TObjectPtr<AReplayEffects> ReplayStudies;
    UPROPERTY(EditInstanceOnly, Category="Views") TObjectPtr<AStormStudy> Storm;
    UPROPERTY(EditAnywhere, Category="Views", meta=(ClampMin="0", ClampMax="75")) float ContactCameraElevation = 21.f;

    UFUNCTION(BlueprintCallable) void StudioView();
    UFUNCTION(BlueprintCallable) void ContactView();
    UFUNCTION(BlueprintCallable) void SeaView();
    UFUNCTION(BlueprintCallable) void PoolView();
    UFUNCTION(BlueprintCallable) void FireworkView();
    UFUNCTION(BlueprintCallable) void OilView();
    UFUNCTION(BlueprintCallable) void StormView();
    UFUNCTION(BlueprintCallable) void PuddleView();
    UFUNCTION(BlueprintCallable) void ReplayStudy();
    UFUNCTION(BlueprintCallable) void ToggleWater();
    UFUNCTION(BlueprintCallable) void ToggleLava();
    UFUNCTION(BlueprintCallable) void DivertWater();
    UFUNCTION(BlueprintCallable) void ToggleBow();
private:
    UPROPERTY() TObjectPtr<UProceduralMeshComponent> Sea;
    UPROPERTY() TObjectPtr<UProceduralMeshComponent> Fall;
    UPROPERTY() TObjectPtr<UProceduralMeshComponent> Lava;
    UPROPERTY() TObjectPtr<UPointLightComponent> LavaGlow;
    UPROPERTY() TObjectPtr<UNiagaraComponent> Steam;
    UPROPERTY() TObjectPtr<UNiagaraComponent> Spray;
    UPROPERTY() TObjectPtr<UNiagaraComponent> Smoke;
    UPROPERTY(Transient) TObjectPtr<ASnowExhibit> Snow;
    UPROPERTY(Transient) TObjectPtr<ACameraActor> StudyCamera;
    UPROPERTY(Transient) TObjectPtr<UMaterialInstanceDynamic> Molten;
    UPROPERTY(Transient) TObjectPtr<ARainPuddleStudy> Puddles;
    int32 View = 2;
    bool bWater = true, bHot = true, bDiverted = false, bBow = true;
    bool bSpraying = false, bSteaming = false;
    bool bQuenching = true;
    float CooledFraction = 0.f;
    float Orbit = 0.f;
    bool bPuddleHighAngle = false;
    void SnowfieldView();
    void SnowstormView();
    void ChooseView(int32 Index);
    void PositionCamera();
    void UpdateSources();
    void TogglePuddleAngle();
    void TogglePuddleMotion();
};
