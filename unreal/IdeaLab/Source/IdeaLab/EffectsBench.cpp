#include "EffectsBench.h"
#include "Components/InputComponent.h"
#include "Components/LightComponent.h"
#include "Engine/PointLight.h"
#include "Engine/World.h"
#include "InputCoreTypes.h"
#include "Materials/MaterialParameterCollection.h"
#include "Materials/MaterialParameterCollectionInstance.h"
#include "NiagaraActor.h"
#include "NiagaraComponent.h"

AEffectsBench::AEffectsBench()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AEffectsBench::BeginPlay()
{
    Super::BeginPlay();
    EnableInput(GetWorld()->GetFirstPlayerController());
    if (InputComponent)
    {
        InputComponent->BindKey(EKeys::F, IE_Pressed, this, &AEffectsBench::ToggleFire);
        InputComponent->BindKey(EKeys::L, IE_Pressed, this, &AEffectsBench::ToggleLaser);
    }
    if (Firelight)
        FullFirelight = Firelight->GetLightComponent()->Intensity;
}

void AEffectsBench::ToggleFire()
{
    bFireOn = !bFireOn;
    for (ANiagaraActor* Source : {Hearth.Get(), Smoke.Get()})
    {
        if (!Source) continue;
        UNiagaraComponent* Particles = Source->GetNiagaraComponent();
        if (bFireOn)
            Particles->Activate();
        else
            Particles->Deactivate();
    }
}

void AEffectsBench::ToggleLaser()
{
    bLaserOn = !bLaserOn;
}

void AEffectsBench::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    const float Time = GetWorld()->GetTimeSeconds();
    const float Wave = FMath::Cos(2.f * PI * Time / FMath::Max(.2f, PulsePeriod));
    const float Pulse = bLaserOn ? FMath::SmoothStep(-.12f, .74f, Wave) : 0.f;
    if (LaserParameters)
        GetWorld()->GetParameterCollectionInstance(LaserParameters)->SetScalarParameterValue(TEXT("Pulse"), Pulse);
    if (Firelight)
    {
        FuelGlow = FMath::FInterpTo(FuelGlow, bFireOn ? 1.f : 0.f, DeltaSeconds, 2.f);
        const float Flicker = 1.f + .17f * FMath::PerlinNoise1D(Time * 8.f);
        Firelight->GetLightComponent()->SetIntensity(FullFirelight * FuelGlow * Flicker);
    }
}
