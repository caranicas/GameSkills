---
name: 3d-model-review
description: Refine 3D models against design references and diagnose silhouette, fitted parts, shading or texture problems on props, environments, equipment and characters.
---

# 3D model review

## Fit the form

Start from the current editable model and the reference that governs the feature. Reproduce the reported angle and choose a second view that reveals depth or overlap. Register the views with shared landmarks and uniform scale. A drawing can shift the pose between views, so use stable landmarks on the part being fitted.

Identify the surface that makes the visible edge. For example, a lid can look too thick because the gasket beneath it protrudes. Inspect the cross-section and the fit to the housing before reducing the lid. Shape the planes that define the silhouette and carry their transitions into adjacent surfaces. Preserve the sharp or soft edges called for by the design.

## Identify what makes a mark

Capture the previous model and revision from the same camera with matched light, exposure and display transform. Choose the diagnostic that tests the suspected cause.

| Observation | What to inspect |
| --- | --- |
| The ridge or dent persists in neutral clay | Check the silhouette, surface normals and intersections around the edge. An oblique view can reveal which part casts the shadow. |
| A stripe or highlight persists in unlit base color | Inspect the pigment, UVs and projection boundaries on the visible surface. |
| The mark appears only in the lit material | Move the key light. Follow how the mark responds, then check contact shadows, roughness or reflections where it appears. |

For a suspected false shadow, compare grayscale values in the affected patch and on an adjoining plane of the same material. Balanced light helps when the key favors one side. Return to color and inspect the actual edge for a hue or saturation shift even when the values agree.

## Recheck the finish on the new shape

Choose how to build a detail by what it contributes at the intended scale. Use geometry where the detail breaks the outline, opens a gap or casts a distinct contact shadow. For a shallow relief or a flush marking, test a normal map or local pigment on the supporting surface. When projecting from reference art, mask overlapping parts and rotate away from the projection camera to inspect the result.

After reshaping a textured part, rotate it through the angles that reveal newly exposed surfaces. Look for stretched paint, a seam, or pigment that still describes the old contour. Where a repair is needed, sample clean local color from the same material, protect the boundary and check it in unlit color and studio light. For a bare-metal or glossy finish, check the highlight across the reshaped edge as the light moves.

Judge the revision at its intended viewing distance and at the angle that exposed the defect. Keep the comparison tied to the saved editable version. Record any tradeoff that matters for the next pass, such as a cleaner front outline that opens a gap from the side.
