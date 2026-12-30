#include "ShallowPuddleSurface.h"
#include "Engine/Texture2D.h"
#include "Math/Float16Color.h"
#include "Materials/MaterialInstanceDynamic.h"

namespace
{
float ShoreRadius(float Angle, float Phase)
{
    return 1.f + .17f * FMath::Sin(3.f * Angle + Phase) + .085f * FMath::Cos(5.f * Angle - 2.f * Phase)
        + .040f * FMath::Sin(9.f * Angle + Phase) + .023f * FMath::Cos(15.f * Angle + Phase);
}
}

UShallowPuddleSurface::UShallowPuddleSurface(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    SetCollisionEnabled(ECollisionEnabled::NoCollision);
    SetCastShadow(false);
}

void UShallowPuddleSurface::Build(const TArray<FPuddleFootprint>& InFootprints, UMaterialInterface* Water,
                                 UMaterialInterface* Damp)
{
    Footprints.Reset();
    for (const FPuddleFootprint& Pool : InFootprints)
    {
        if (Pool.Radii.X > 0 && Pool.Radii.Y > 0 && Footprints.Num() < 256)
            Footprints.Add(Pool);
    }
    constexpr int32 Sides = 128;
    for (int32 Section = 0; Section < 2; ++Section)
    {
        const bool bWater = Section == 1;
        const float Z = bWater ? WaterLevel : .26f;
        const float Rings[] = {bWater ? .93f : .96f, bWater ? 1.f : 1.16f};
        TArray<FVector> Points, Normals;
        TArray<FVector2D> UVs;
        TArray<FLinearColor> Colors;
        TArray<FProcMeshTangent> Tangents;
        TArray<int32> Triangles;
        auto AddPoint = [&](FVector2D XY, float Weight, int32 PoolIndex)
        {
            Points.Emplace(XY.X, XY.Y, Z);
            Normals.Add(FVector::UpVector);
            UVs.Add(XY); // Centimeters in the same coordinates as contact positions.
            Colors.Emplace(Weight, Weight, PoolIndex / 255.f, 1.f);
            Tangents.Emplace(1.f, 0.f, 0.f);
        };
        for (int32 PoolIndex = 0; PoolIndex < Footprints.Num(); ++PoolIndex)
        {
            const FPuddleFootprint& Pool = Footprints[PoolIndex];
            const int32 Start = Points.Num();
            AddPoint(Pool.Center, 1.f, PoolIndex);
            for (int32 Ring = 0; Ring < 2; ++Ring)
            {
                for (int32 I = 0; I < Sides; ++I)
                {
                    const float Angle = 2.f * PI * I / Sides;
                    const FVector2D Direction(FMath::Cos(Angle), FMath::Sin(Angle));
                    const float RoughEdge = bWater ? 1.f : 1.f + .045f * FMath::Sin(13.f * Angle + Pool.Phase);
                    const FVector2D XY =
                        Pool.Center + Direction * Pool.Radii * (Rings[Ring] * ShoreRadius(Angle, Pool.Phase) * RoughEdge);
                    AddPoint(XY, Ring == 0 ? 1.f : 0.f, PoolIndex);
                }
            }
            for (int32 I = 0; I < Sides; ++I)
            {
                const int32 A = Start + 1 + I;
                const int32 B = Start + 1 + (I + 1) % Sides;
                Triangles.Append({Start, B, A, A, B, A + Sides, B, B + Sides, A + Sides});
            }
        }
        CreateMeshSection_LinearColor(Section, Points, Triangles, Normals, UVs, Colors, Tangents, false);
    }
    SetMaterial(0, Damp);
    WaterMaterial = CreateDynamicMaterialInstance(1, Water);
    ContactTexture = UTexture2D::CreateTransient(ContactCapacity, 2, PF_FloatRGBA);
    ContactTexture->SRGB = false;
    ContactTexture->NeverStream = true;
    ContactTexture->Filter = TF_Nearest;
    ContactTexture->UpdateResource();
    if (WaterMaterial)
        WaterMaterial->SetTextureParameterValue(TEXT("Contacts"), ContactTexture);
    ClearContacts();
}

bool UShallowPuddleSurface::Covers(FVector2D Position) const
{
    return FindFootprint(Position) != INDEX_NONE;
}

int32 UShallowPuddleSurface::FindFootprint(FVector2D Position) const
{
    for (int32 I = 0; I < Footprints.Num(); ++I)
    {
        const FPuddleFootprint& Pool = Footprints[I];
        const FVector2D P = (Position - Pool.Center) / Pool.Radii;
        if (P.SizeSquared() <= FMath::Square(ShoreRadius(FMath::Atan2(P.Y, P.X), Pool.Phase)))
            return I;
    }
    return INDEX_NONE;
}

bool UShallowPuddleSurface::AddWaterContact(FVector WorldPosition, float Strength, float RadiusCm)
{
    const FVector Local = GetComponentTransform().InverseTransformPosition(WorldPosition);
    const FVector2D XY(Local);
    const int32 FootprintIndex = FindFootprint(XY);
    if (FMath::Abs(Local.Z - WaterLevel) > 5.f || FootprintIndex == INDEX_NONE || Strength <= 0.f || RadiusCm <= 0.f)
        return false;

    if (Contacts.Num() == ContactCapacity)
    {
        // Retain a strong recent impulse if the contact buffer fills during heavy rain.
        int32 Weakest = 0;
        auto Weight = [](const FContact& Contact) { return Contact.Strength * FMath::Exp(-2.f * Contact.Age); };
        for (int32 I = 1; I < Contacts.Num(); ++I)
            if (Weight(Contacts[I]) < Weight(Contacts[Weakest]))
                Weakest = I;
        if (Strength <= Weight(Contacts[Weakest]))
            return false;
        Contacts.RemoveAtSwap(Weakest, EAllowShrinking::No);
    }
    Contacts.Add({XY, 0.f, FMath::Min(Strength, 3.f), FMath::Clamp(RadiusCm, 1.f, 20.f), FootprintIndex});
    return true;
}

void UShallowPuddleSurface::Advance(float DeltaSeconds)
{
    Clock += DeltaSeconds;
    for (FContact& Contact : Contacts)
        Contact.Age += DeltaSeconds;
    Contacts.RemoveAllSwap([](const FContact& Contact) { return Contact.Age >= 2.25f; }, EAllowShrinking::No);
    UploadContacts();
    if (WaterMaterial)
        WaterMaterial->SetScalarParameterValue(TEXT("WaterTime"), Clock);
}

void UShallowPuddleSurface::ClearContacts()
{
    Contacts.Reset();
    UploadContacts();
}

void UShallowPuddleSurface::SetRefractionEnabled(bool bEnabled)
{
    if (WaterMaterial)
        WaterMaterial->SetScalarParameterValue(TEXT("RefractionEnabled"), bEnabled ? 1.f : 0.f);
}

void UShallowPuddleSurface::UploadContacts()
{
    if (!ContactTexture || !WaterMaterial)
        return;
    WaterMaterial->SetScalarParameterValue(TEXT("ContactCount"), Contacts.Num());
    if (Contacts.IsEmpty())
        return;

    auto* Pixels = new FFloat16Color[ContactCapacity * 2]();
    for (int32 I = 0; I < Contacts.Num(); ++I)
    {
        const FContact& C = Contacts[I];
        Pixels[I] = FFloat16Color(FLinearColor(C.Position.X, C.Position.Y, C.Age, C.Strength));
        Pixels[I + ContactCapacity] = FFloat16Color(FLinearColor(C.Radius, C.FootprintIndex, 0.f, 0.f));
    }
    auto* Region = new FUpdateTextureRegion2D(0, 0, 0, 0, ContactCapacity, 2);
    ContactTexture->UpdateTextureRegions(0, 1, Region, ContactCapacity * sizeof(FFloat16Color),
        sizeof(FFloat16Color), reinterpret_cast<uint8*>(Pixels),
        [](uint8* Data, const FUpdateTextureRegion2D* Regions)
        {
            delete[] reinterpret_cast<FFloat16Color*>(Data);
            delete Regions;
        });
}
