#pragma once

#include "GameFramework/Actor.h"
#include "EffectsBench.generated.h"

class ANiagaraActor;
class APointLight;
class UMaterialParameterCollection;

UCLASS()
class IDEALAB_API AEffectsBench : public AActor
{
    GENERATED_BODY()

public:
    AEffectsBench();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

    UPROPERTY(EditInstanceOnly, Category="Effects")
    TObjectPtr<ANiagaraActor> Hearth;

    UPROPERTY(EditInstanceOnly, Category="Effects")
    TObjectPtr<APointLight> Firelight;

    UPROPERTY(EditInstanceOnly, Category="Effects")
    TObjectPtr<ANiagaraActor> Smoke;

    UPROPERTY(EditInstanceOnly, Category="Effects")
    TObjectPtr<UMaterialParameterCollection> LaserParameters;

    UPROPERTY(EditAnywhere, Category="Effects", meta=(ClampMin="0.2", Units="s"))
    float PulsePeriod = 2.4f;

    UFUNCTION(BlueprintCallable, Category="Effects")
    void ToggleFire();

    UFUNCTION(BlueprintCallable, Category="Effects")
    void ToggleLaser();

private:
    float FullFirelight = 0.f;
    float FuelGlow = 1.f;
    bool bFireOn = true;
    bool bLaserOn = true;
};
