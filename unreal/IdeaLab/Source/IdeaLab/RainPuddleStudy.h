#pragma once

#include "GameFramework/Actor.h"
#include "RainPuddleStudy.generated.h"

class UProceduralMeshComponent;
class UDirectionalLightComponent;
class URectLightComponent;
class UShallowPuddleSurface;

UCLASS()
class ARainPuddleStudy : public AActor
{
    GENERATED_BODY()

public:
    ARainPuddleStudy();
    void BeginPlay() override;
    void Tick(float DeltaSeconds) override;
    void SetRunning(bool bRunning);
    void ToggleRain();
    void ToggleRefraction();
    void ToggleMotion();
    void Footstep();

private:
    struct FDrop
    {
        FVector Landing;
        float Height;
        float Speed;
        float Length;
        float Width;
        float Opacity;
    };

    struct FSplash
    {
        FVector Origin;
        FVector Launch;
        float Age;
        float Life;
    };

    UPROPERTY() TObjectPtr<UShallowPuddleSurface> Surface;
    UPROPERTY() TObjectPtr<UProceduralMeshComponent> Weather;
    UPROPERTY() TObjectPtr<URectLightComponent> WarmLight;
    UPROPERTY() TObjectPtr<URectLightComponent> CoolLight;
    UPROPERTY() TObjectPtr<UDirectionalLightComponent> RippleLight;
    UPROPERTY() TObjectPtr<UMaterialInterface> WaterMaterial;
    UPROPERTY() TObjectPtr<UMaterialInterface> DampMaterial;
    UPROPERTY() TObjectPtr<UMaterialInterface> RainMaterial;
    FRandomStream Random{1492};
    TArray<FDrop> Drops;
    TArray<FSplash> Splashes;
    float BirthCredit = 0.f;
    bool bRain = true;
    bool bRefraction = true;
    bool bMotionPaused = false;

    void SpawnDrop(bool bPrefill);
    void Splash(FVector Origin, int32 Count, float Speed);
    void DrawWeather() const;
};
