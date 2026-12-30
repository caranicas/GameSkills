#pragma once

#include "ProceduralMeshComponent.h"
#include "ShallowPuddleSurface.generated.h"

class UMaterialInstanceDynamic;
class UTexture2D;

USTRUCT(BlueprintType)
struct FPuddleFootprint
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Puddle") FVector2D Center = FVector2D::ZeroVector;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Puddle") FVector2D Radii = FVector2D(80, 100);
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Puddle") float Phase = 0.f;
};

// Horizontal shallow water in component space. Sources submit a resolved world-space contact.
UCLASS(ClassGroup=(Effects), meta=(BlueprintSpawnableComponent))
class IDEALAB_API UShallowPuddleSurface : public UProceduralMeshComponent
{
    GENERATED_BODY()

public:
    explicit UShallowPuddleSurface(const FObjectInitializer& ObjectInitializer);

    void Build(const TArray<FPuddleFootprint>& InFootprints, UMaterialInterface* Water, UMaterialInterface* Damp);
    bool Covers(FVector2D Position) const;
    float GetWaterLevel() const { return WaterLevel; }
    void Advance(float DeltaSeconds);
    void ClearContacts();
    void SetRefractionEnabled(bool bEnabled);

    UFUNCTION(BlueprintCallable, Category="Puddle")
    bool AddWaterContact(FVector WorldPosition, float Strength = 1.f, float RadiusCm = 3.f);

private:
    struct FContact
    {
        FVector2D Position = FVector2D::ZeroVector;
        float Age = 0.f;
        float Strength = 0.f;
        float Radius = 0.f;
        int32 FootprintIndex = INDEX_NONE;
    };

    // One row of positions, ages and strengths, one row of impulse sizes.
    static constexpr int32 ContactCapacity = 48;
    static constexpr float WaterLevel = .58f;
    TArray<FPuddleFootprint> Footprints;
    TArray<FContact> Contacts;
    UPROPERTY(Transient) TObjectPtr<UMaterialInstanceDynamic> WaterMaterial;
    UPROPERTY(Transient) TObjectPtr<UTexture2D> ContactTexture;
    float Clock = 0.f;

    int32 FindFootprint(FVector2D Position) const;
    void UploadContacts();
};
