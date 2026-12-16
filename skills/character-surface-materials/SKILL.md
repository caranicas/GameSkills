---
name: character-surface-materials
description: Author and diagnose Blender materials for game characters. Use for painted likeness, facial projection bleed, hair and beard pigment, and the cloth, leather or metal surfaces of a character's outfit.
---

# Character surface materials

Use the [game art reference selection guide](../game-art-reference-selection/SKILL.md) for source locations. Start with the editable character, its construction turnaround and an approved surface reference under comparable light. Identify the marking or material that looks wrong at figure or portrait scale.

## Locate the cause

For a [skin color cast](references/maps.md#repair-a-transferred-surface), compare hue as well as lightness before adjusting a shared material. If a marking looks muddy, mute fine detail and trace its main contour, width changes and taper. Check whether bump or normal detail still follows the obsolete edge.

- Use [3D model review](../3d-model-review/SKILL.md) to distinguish form, paint and lighting. Register the illustrated facial landmarks and inspect both profiles when the key favors one side. For a suspected painted band, use the [skin lightness sampling method](references/maps.md#repair-a-transferred-surface).
- When a dark marking stays on the face in unlit color and disappears in clay, trace it in the active paint or projection. Inspect both sides independently. Sample clean pigment from the adjoining plane and mask up to the actual boundary on each side. Check the repair at the angle that first exposed it.
- When transferring facial pigment from a frontal drawing, intersect the painted skin mask with skin on the receiving model. Check depth from the registration camera as well. Hair, a hood or a beard behind the cheek can pick up the same pigment on rotation. Check the repair from three-quarter and profile before keeping it.
- For a gaze correction, register the inner and outer corners of each eye independently. Compare where the iris sits between those corners, how much of it the lid covers and how much white shows on either side. Judge both eyes together at portrait size, head-on and from both three-quarter views. Follow the gaze and asymmetry in the art. For projected facial features, also inspect a view withheld from paint registration.

## Build the surface

Where long hair overlaps a clipped area, sample each region separately. After moving a lock, inspect its underside and the exposed scalp behind the ear in unlit profile. Pigment left at the old hairline stays fixed when the key light reverses. Check the new contact shadow under both key directions.

After a sculpt change, give the affected material a dedicated texture pass. Inspect the newly exposed skin, beard or garment at the edge of the edit as well as the surface that moved. Use the [surface repair checks](references/maps.md#repair-a-transferred-surface) when the outline reads correctly in clay but the colored model still suggests the old shape.

1. Inventory the mesh's UV sets, material slots, visible accessories, existing maps, color spaces and packed references. Use stable, non-overlapping UV islands for unique pigment, tattoos and seams. Repeating cloth and leather grain can tile underneath garment-specific details. Preserve useful source UVs and label each reference projection explicitly. A front or profile drawing can supply paint for visible surfaces. Anchor that paint to the mesh before the camera turns.
2. Group the visible surfaces by how they respond to light. Mask overlapping parts before projection so each marking lands on its intended surface. Extend color into UV gutters. Review both an atlas enlargement and the character at roster scale before paying for more resolution.
3. Build the small set of maps that describe the character's surfaces. Start with base color, then vary roughness where fabric, skin, polished leather or hardware respond differently. Assign metal only to exposed metal. Use scalar values for uniform materials. Use a separate mask, normal or occlusion map when it supplies an observed surface detail or a required target channel. See [authoring and baking maps](references/maps.md) for channel setup, baking and Blender commands.
4. Keep the art direction in the surface response. Recover a neutral base color where the drawing bakes in a side shadow. Use the construction turnaround to choose how many distinct light and dark shapes a feature needs. More detailed source art can establish identity while the turnaround sets the detail visible at portrait scale. If a cheek or mouth looks muddy, recover the main skin plane and the edge that defines the expression. Where the drawing groups hair into a dark mass, let the modeled planes catch the light. Where it simplifies an eye, start with the visible iris, lid and eye corners. Add strands, color bands, iris rings or glints only where they carry a visible feature in this character's art. Compare the result under both key directions.

For a game-bound derivative, distinguish authoring material regions from runtime material sections. Many solid-color regions can share a palette, atlas or supported vertex-color shader while preserving their roughness and metal response. Compare the section savings with texture memory and shader cost before choosing. Bake only inputs that vary: use constants for uniform channels, including black emissive, and test resolution at the actual portrait and figure sizes. A constant channel inside an otherwise useful packed map does not make that whole texture redundant. See [runtime delivery checks](../character-sculpt-review/references/runtime-delivery.md) when preparing or assessing an export.

## Review equipment materials

Render a small, matched lit and clay view before adding painted detail. When a reel reads as a smooth drum in both, check whether its winding is buried below the hub surface. When a lens reads as a flat lamp, check the recessed surround, curved tinted glass and size of the emissive core separately. Keep housing edge wear on exposed bevels and paint or light effects off contact surfaces. Verify material appearance on a freshly imported export when procedural authoring shaders are simplified or baked.

Inspect thin trim against curved armor from the front and in profile. A flat strip can look painted on from above while its ends pass through the shell. Form raised bindings to the same cross sections as the underlying surface, then check the seam in clay and the exported material under the same camera.

## Decide what to keep

Reopen the authored or baked sibling. Check the matching views with clay, flat base color and the lit material. Inspect another angle for duplicated features, broken markings, projection bleed and misplaced reflections. Test the production atlas under a second light and at reduced resolution for seam bleed. Reopen the saved checkpoint and verify which image and UV or projection each shader input actually samples, the color spaces and any packed channel order. For a localized repair, retain the last accepted neighboring paint. If the atlas layout is unchanged, compare decoded pixels outside the edit mask, including alpha. Check the packed bytes of other protected maps and inspect the repaired boundary on the reopened model.

At sign-off, pack the selected maps into the editable model or save them with the item's repo source using relative paths. Reopen it with scratch unavailable and verify the shader inputs and final appearance. Keep the reviewed comparison with the editable model.

When a new chin or cheek develops a second edge, compare the earliest clean clay capture with the current mesh. If an earlier local surface and its split normals already describe the feature, recover them by verified vertex correspondence and retain the current painted feature. Reopen and compare the original, recovered and relit portraits before keeping an added overlay.

Record the source, symptom, changed region or map, before/after evidence and keep/revise decision. Rate shape and surface quality separately when they disagree. Keep a visible texture regression open even when the silhouette is close.
