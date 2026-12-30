#pragma once

#include "ProceduralMeshComponent.h"

struct FEffectCards
{
    TArray<FVector> Points;
    TArray<FVector2D> UV;
    TArray<FLinearColor> Colors;

    void Strip(FVector A, FVector B, FVector Across, float BaseWidth, float TipWidth, FLinearColor Color)
    {
        Points.Append(
            {A - Across * BaseWidth, A + Across * BaseWidth, B + Across * TipWidth, B - Across * TipWidth});
        UV.Append({{0, 0}, {1, 0}, {1, 1}, {0, 1}});
        for (int32 K = 0; K < 4; ++K)
            Colors.Add(Color);
    }
    void Draw(UProceduralMeshComponent* Mesh, bool bSRGBConversion = false)
    {
        if (Points.IsEmpty())
        {
            if (Mesh->GetNumSections())
                Mesh->ClearAllMeshSections();
            return;
        }
        // Keep the scene proxy as trails and flames change length. Unused quads
        // collapse onto the last vertex, so their bounds stay inside the effect.
        const auto* Section = Mesh->GetProcMeshSection(0);
        const int32 PreviousCapacity = Section ? Section->ProcVertexBuffer.Num() : 0;
        const int32 Capacity = FMath::Max(PreviousCapacity, int32(FMath::RoundUpToPowerOfTwo(Points.Num())));
        const FVector Last = Points.Last();
        while (Points.Num() < Capacity)
        {
            Points.Add(Last);
            UV.Add(FVector2D::ZeroVector);
            Colors.Add(FLinearColor::Transparent);
        }
        // Both paths must pack the same bytes for material inputs such as phase and age.
        if (Capacity == PreviousCapacity)
            Mesh->UpdateMeshSection_LinearColor(0, Points, {}, UV, Colors, {}, bSRGBConversion);
        else
        {
            TArray<int32> Triangles;
            Triangles.Reserve(Capacity / 4 * 6);
            for (int32 I = 0; I < Capacity; I += 4)
                Triangles.Append({I, I + 2, I + 1, I, I + 3, I + 2});
            Mesh->CreateMeshSection_LinearColor(0, Points, Triangles, {}, UV, Colors, {}, false, bSRGBConversion);
        }
    }
};
