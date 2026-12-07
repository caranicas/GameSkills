#pragma once

#include "ProceduralMeshComponent.h"

inline float OceanGridAxis(float T)
{
    const float S = 2.f * T - 1.f;
    return S * (2600.f + 87000.f * FMath::Pow(FMath::Abs(S), 3.f));
}

// UVs run along the sheet, including curved sheets such as the waterfall.
template <typename F>
void BuildWaterGrid(UProceduralMeshComponent* Mesh, int32 Across, int32 Along, F Position,
                    UMaterialInterface* Material)
{
    TArray<FVector> Points, Normals;
    TArray<FVector2D> UV;
    TArray<int32> Indices;
    TArray<FProcMeshTangent> Tangents;
    for (int32 Y = 0; Y <= Along; ++Y)
    {
        for (int32 X = 0; X <= Across; ++X)
        {
            const float U = float(X) / Across, V = float(Y) / Along;
            const FVector Du =
                (Position(FMath::Min(1.f, U + .001f), V) - Position(FMath::Max(0.f, U - .001f), V))
                    .GetSafeNormal();
            const FVector Dv =
                (Position(U, FMath::Min(1.f, V + .001f)) - Position(U, FMath::Max(0.f, V - .001f)))
                    .GetSafeNormal();
            Points.Add(Position(U, V));
            Normals.Add(FVector::CrossProduct(Du, Dv).GetSafeNormal());
            Tangents.Emplace(Du, false);
            UV.Emplace(U, V);
            if (X < Across && Y < Along)
            {
                const int32 A = Y * (Across + 1) + X, B = A + Across + 1;
                Indices.Append({A, B, A + 1, A + 1, B, B + 1});
            }
        }
    }
    Mesh->CreateMeshSection_LinearColor(0, Points, Indices, Normals, UV, {}, Tangents, false);
    Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Mesh->SetMaterial(0, Material);
}
