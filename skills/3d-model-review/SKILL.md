---
name: 3d-model-review
description: Compare 3D models with design references and diagnose silhouette, fit, surface shading and deformation in motion.
---

# 3D model review

## Fit the form

For full-body characters use the [seven-view silhouette workflow](../character-sculpt-review/references/seven-views.md). Compare the assembled figure and each defining mass. Measure the peak, widest section, intermediate widths and where each edge turns. Equal height and width can hide the wrong taper. Inspect the gaps between limbs and the outline of carried equipment before detailing.

Start from the current editable model and the reference that governs the feature. Reproduce the reported angle and choose a second view that reveals depth or overlap. Register the views with shared landmarks and uniform scale. A drawing can shift the pose between views, so use stable landmarks on the part being fitted.

Identify the surface that makes the visible edge. For example, a lid can look too thick because the gasket beneath it protrudes. Inspect the cross-section and the fit to the housing before reducing the lid. Shape the planes that define the silhouette and carry their transitions into adjacent surfaces. Preserve the sharp or soft edges called for by the design.

For a proportion check, place the same grid over the drawing and the matched orthographic render. Align the ground line and one stable upper landmark using uniform scale. Compare the front and rear contours on the same grid rows. If a raised layer floats at one end, locate the point where clearance should give way to contact. Fit the underside there, then rotate the model to check the outer thickness and overlap.

## Identify what makes a mark

For an animated or emissive surface that reads flat, hold the camera and flow time fixed and lower the emission. Inspect the outline, ground contact and broad folds in grazing light. Restore the emission and watch whether moving highlights reveal those planes. Compare the revised effect at the player camera before using a close-up to judge fine detail.

Capture the previous model and revision from the same camera with matched light, exposure and display transform. Label the studio, neutral clay and unlit base-color views. For an ambiguous stripe, reverse the key light while holding the camera, exposure and fill fixed. Part of the stripe may move with the shadow while a painted edge stays in place. Compare the shadow with the drawing before deciding to change it.

| Observation | What to inspect |
| --- | --- |
| The ridge or dent persists in neutral clay | Check the silhouette, surface normals and intersections around the edge. An oblique view can reveal which part casts the shadow. |
| A stripe or highlight persists in unlit base color | Inspect the pigment, UVs and projection boundaries on the visible surface. |
| The mark appears only in the lit material | Move the key light. Follow how the mark responds, then check contact shadows, roughness or reflections where it appears. |

For a suspected false shadow, compare grayscale values in the affected patch and on an adjoining plane of the same material. Balanced light helps when the key favors one side. Return to color and inspect the actual edge for a hue or saturation shift even when the values agree.

For character paint, UV projection and bakes, use [character surface review](references/character-surfaces.md).

## Recheck the finish on the new shape

Choose how to build a detail by what it contributes at the intended scale. Use geometry where the detail breaks the outline, opens a gap or casts a distinct contact shadow. For a shallow relief or a flush marking, test a normal map or local pigment on the supporting surface. When projecting from reference art, mask overlapping parts and rotate away from the projection camera to inspect the result.

After reshaping a textured part, rotate it through the angles that reveal newly exposed surfaces. Look for stretched paint, a seam, or pigment that still describes the old contour. Where a repair is needed, sample clean local color from the same material, protect the boundary and check it in unlit color and studio light. For a bare-metal or glossy finish, check the highlight across the reshaped edge as the light moves.

Judge the revision at its intended viewing distance and at the angle that exposed the defect. Keep the comparison tied to the saved editable version. Record any tradeoff that matters for the next pass, such as a cleaner front outline that opens a gap from the side.

## Check the fit in motion

Watch the approach, accent, hold and recovery at playback speed. Sample consecutive frames through the largest displacement and the transition to the next pose. Measure planted contact drift and check whether a reaching hand covers the face or passes through clothing. When the joint path is smooth but the sleeve jumps, inspect the affected vertices and weights. Record the mesh, clip, camera and sample interval.

When reviewing an animated surface with attached effects, follow one identifiable patch through several frames. Check where the bright base meets the surface, where the tip separates, and where the detached material travels when the source moves on. Use the same camera and trigger time for both versions so differences in perspective or playback phase cannot hide slipping or synchronized motion.
Choose a pose that separates parts that touch at rest. Follow both ends of a strap or cloth edge as the joint bends. Watch which surface each end travels with and whether the neighboring panel stretches. Save the clip, frame or timestamp, and camera so the revision can be judged at the exact point where the fit failed.

When the symptom follows a playable route or only appears in the runtime scene, use [Focused Game Playtest Audits](../game-playtest-audits/SKILL.md) to record the build, route and observable evidence. Use its technique index in review mode when the comparison needs to isolate a scene or rendering decision.
