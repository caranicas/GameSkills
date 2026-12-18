---
name: character-surface-materials
description: Author Blender materials for game characters. Use for painted likeness, facial paint projection, hair and beard pigment, and the cloth, leather or metal surfaces of a character's outfit.
---

# Character surface materials

Start with the editable character and its selected construction and surface references. Follow [game art reference selection](../game-art-reference-selection/SKILL.md) to select comparable views.

## Build the surface

Sample clipped hair and long locks separately. After changing the sculpt, give the reshaped and newly exposed surfaces a dedicated texture pass. Restrict projected facial pigment by receiving material and camera depth. Register each eye to its own corners and follow the gaze and asymmetry of the art.

1. Inventory the mesh's UV sets, material slots, visible accessories, existing maps, color spaces and packed references. Use stable, non-overlapping UV islands for unique pigment, tattoos and seams. Repeating cloth and leather grain can tile underneath garment-specific details. Preserve useful source UVs and label each reference projection explicitly. A front or profile drawing can supply paint for visible surfaces. Anchor that paint to the mesh before the camera turns.
2. Group the visible surfaces by how they respond to light. Mask overlapping parts before projection so each marking lands on its intended surface. Extend color into UV gutters.
3. Build the small set of maps that describe the character's surfaces. Start with base color, then vary roughness where fabric, skin, polished leather or hardware respond differently. Assign metal only to exposed metal. Use scalar values for uniform materials. Use a separate mask, normal or occlusion map when it supplies an observed surface detail or a required target channel. See [authoring and baking maps](references/maps.md) for channel setup, baking and Blender commands.
4. Keep the art direction in the surface response. Recover a neutral base color where the drawing bakes in a side shadow. Use the construction turnaround to choose how many distinct light and dark shapes a feature needs. More detailed source art can establish identity while the turnaround sets the detail visible at portrait scale. Establish the main skin plane and the edge that defines the expression. Where the drawing groups hair into a dark mass, let the modeled planes catch the light. Where it simplifies an eye, start with the visible iris, lid and eye corners. Add strands, color bands, iris rings or glints only where they carry a visible feature in this character's art.

For a game-bound derivative, distinguish authoring material regions from runtime material sections. Many solid-color regions can share a palette, atlas or supported vertex-color shader while preserving their roughness and metal response. Compare the section savings with texture memory and shader cost before choosing. Bake only inputs that vary: use constants for uniform channels, including black emissive, and test resolution at the actual portrait and figure sizes. A constant channel inside an otherwise useful packed map does not make that whole texture redundant. See [runtime delivery checks](../character-sculpt-review/references/runtime-delivery.md) when preparing or assessing an export.

On equipment, apply edge wear to exposed bevels and fit raised bindings to the shell's cross sections. Keep contact surfaces clear of paint and light effects.

## Save and review

Pack the selected maps into the editable model or save them with the source using relative paths. Run the [character surface review](../3d-model-review/references/character-surfaces.md) on the saved result and any target export. Correct the affected channels and repeat the matched views. Keep the reviewed comparison with the editable model.
