---
name: character-surface-materials
description: Author Blender materials, UV projections, textures and bakes for game characters, worn equipment and props. Use for painted likeness, facial paint projection, hair and beard pigment, cloth, leather or metal surfaces, texture work after reshaping and preparing materials for export.
---

# Character surface materials

Start with the editable asset and its selected construction and surface references. Follow [game art reference selection](../game-art-reference-selection/SKILL.md) to select comparable views.

## Build the surface

After changing a sculpt or model, give the reshaped and newly exposed surfaces a dedicated texture pass and extend the intended pigment across them. When transferring a face from art, restrict projected facial pigment by receiving material and camera depth. Register each eye to its own corners and follow the gaze and asymmetry of the art. For an undercut, sample clipped hair and long locks separately; carry the short hair on the scalp and let the modeled crown cast its shadow.

1. Inventory the mesh's UV sets, material slots, visible accessories, existing maps, color spaces and packed references. Use stable, non-overlapping UV islands for unique pigment, tattoos and seams. Repeating cloth and leather grain can tile underneath garment-specific details. Preserve useful source UVs and label each reference projection explicitly. A front or profile drawing can supply paint for visible surfaces. Anchor that paint to the mesh before the camera turns.
2. Group the visible surfaces by how they respond to light. Mask overlapping parts before projection so each marking lands on its intended surface. Extend color into UV gutters. When taking skin color from a drawing, leave out the band beside hair and cloth. Their shadows and lit rims land on the skin as gray patches or pale slits. Review both an atlas enlargement and the asset at its intended viewing scale before paying for more resolution.
3. Build the small set of maps that describe the asset's surfaces. Start with base color, then vary roughness where fabric, skin, polished leather or hardware respond differently. Assign metal only to exposed metal. Use scalar values for uniform materials. Use a separate mask, normal or occlusion map when it supplies an observed surface detail or a required target channel. See [authoring and baking maps](references/maps.md) for channel setup, baking and Blender commands.
4. Keep the art direction in the surface response. Recover a neutral base color where the drawing bakes in a side shadow. Use the construction turnaround to choose how many distinct light and dark shapes a feature needs. More detailed source art can establish identity while the turnaround sets the detail visible at portrait scale. Establish the main skin plane and the edge that defines the expression. Turn on stitching, seams and worn edges only for the garments that show them in the drawing, even when a shared cloth preset includes them. Where the drawing groups hair into a dark mass, let the modeled planes catch the light. Where it simplifies an eye, start with the visible iris, lid and eye corners. Add strands, color bands, iris rings or glints only where they carry a visible feature in this character's art. Compare the result under both key directions.

For a reflective eye, set the gaze with iris placement and lid coverage before tuning the corneal highlight. Keep the eye surface response independent of the surrounding skin. For a clipped temple, confine grain to the short hair. When several meshes share a shader, explicitly initialize the mask on every receiver, including the zero value on surfaces such as lids. [Check the saved portrait](../3d-model-review/references/character-surfaces.md#locate-the-cause) under a second light.

Before baking fine detail, inspect the destination UVs around narrow rims and painted edges. Give continuous markings an uninterrupted bake layout and preserve source paint coordinates. Give adjoining surfaces separate space where their colors must stay distinct. For example, keep the lid pigment clear of the eye white.

For a game-bound derivative, distinguish authoring material regions from runtime material sections. Many solid-color regions can share a palette, atlas or supported vertex-color shader while preserving their roughness and metal response. Compare the section savings with texture memory and shader cost before choosing. Bake only inputs that vary: use constants for uniform channels, including black emissive, and test resolution at the actual portrait and figure sizes. A constant channel inside an otherwise useful packed map does not make that whole texture redundant. See [runtime delivery checks](../character-sculpt-review/references/runtime-delivery.md) when preparing or assessing an export.

On faceted cloth and bare skin, place the light and dark regions where the drawing has them, then match the contrast between neighboring planes. On cloth, add the thin light lines along plane edges only where the drawing shows them, and keep them faint. Then [compare the tones and the lines](../3d-model-review/references/character-surfaces.md#compare-tones-on-faceted-cloth-and-skin) on the whole figure.

When every facet has its own texture patch, keep touching facets of similar color together in one piece, store unlike neighbors such as skin and hair apart even when their facets meet at a shallow angle, and extend each piece's own color past its edge by at least the shrink factor you will test, such as 8 pixels for a check at one eighth size. Then run the [distance check](../character-sculpt-review/references/runtime-delivery.md#dark-lines-appear-only-in-the-engine).

On worn equipment and props, apply edge wear to exposed bevels and fit raised bindings to the underlying cross sections. Keep contact surfaces clear of paint and light effects.

## Save and review

Pack the selected maps into the editable model or save them alongside the source using relative paths. Run the [character surface review](../3d-model-review/references/character-surfaces.md) on the saved result and any target export. Correct the affected channels and repeat the matched views. Keep the reviewed comparison with the editable model and retire alternate bakes and interim captures under the project's storage conventions.
