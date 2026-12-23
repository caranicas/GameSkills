# Authoring and baking maps

| Surface input | Source and Blender setup |
| --- | --- |
| Base color | Paint local pigment on the production UVs or bake a reviewed source graph. Use sRGB for the image and connect Color to Base Color. |
| Roughness | Paint a scalar response per material region. Load as Non-Color and connect to Roughness. |
| Metallic | Use a material value or a painted ID for exposed metal. Load as Non-Color. Mask adjacent dielectric surfaces, including those visible through openings. |
| Tangent normal | Bake real high-to-low surface differences with a tested cage or paint a small coherent detail normal. Use Non-Color through a Tangent Space Normal Map node with the matching UV set. |
| Ambient occlusion / packed mask | Bake localized self-occlusion when the target uses it. Keep it available separately from base color. Channel-pack only to a confirmed material contract. |

For directional illustrations, correct cast shadows and strong key-side highlights locally before projection. Protect graphic marks the asset relies on for recognition. Check major planes in clay so they survive a light change. Where a thin foreground part crosses another surface, isolate their paint regions.

## Bake reviewed Principled inputs

Select an explicit destination UV atlas and inspect islands for unwanted overlap. If the source graph samples UVs implicitly, give those nodes an explicit source UV before changing the active UV set. Where a source graph mixes several shaders, choose how to represent that mix in the destination material first. For multiple objects sharing an atlas, assign their islands and bake a combined working mesh or use a multi-object bake designed to preserve previous contributions.

The helper below handles one mesh with directly connected Principled surfaces. It bakes the authored inputs through emission into independent PNGs with padded seams. It creates no replacement material in the source Blender file. Set resolution from the detail the player will actually see. A small metal mask may use the same atlas as other inputs when the target will pack them together.

```powershell
& $blender -b $sculpt --python-exit-code 1 -P "$skill/scripts/bake_surface.py" -- --object $mesh --uv $atlasUV --out $mapFolder --name $asset --size 2048 --maps basecolor roughness metallic
```

Use a fresh basename for each bake. If a destination appears during baking, its contents are preserved. The error identifies any complete maps this run already published. Retry the whole set under a fresh basename. On POSIX systems the output filesystem must support hard links for atomic publication of each PNG.

In a sibling Blender file, bind each resulting image to its corresponding Principled input through an explicit UV Map node. Pack the images if that file will travel. Reopen it, inspect UV seams and compare its render to the authored graph. Baking preserves incorrect pigment as faithfully as correct pigment. Use the visual proof to decide whether a change belongs in paint, UVs, geometry or lighting. Follow [character surface review](../../3d-model-review/references/character-surfaces.md) on the saved authoring and baked files.

## Repair a transferred surface

Use the [surface repair checks](../../3d-model-review/references/character-surfaces.md#repair-a-transferred-surface).

## Choose how to represent a detail

Use geometry for changes to the outline, openings and distinct contact shadows, judged at the intended viewing distance. For a flush marking that would read like a raised wire in geometry, use local pigment and shallow height on the supporting surface.

Use a repeating pattern only where the reference surface has a recurring grain. Place distinctive marks and asymmetric wear on their own UVs. Keep broad changes of plane in the sculpt and use tangent normals or height for smaller changes supported by the art.

When packing a small feathered color repair, fill the RGB underneath its entire alpha transition with the intended local material color so unrelated RGB under transparent texels cannot bleed into a brown or pale halo at the boundary.

Where a translucent attachment shares a mesh with an opaque surface and the receiving shader multiplies texture color by vertex color, assign each section its intended vertex color, including neutral white where modulation is unnecessary.

Use [character surface review](../../3d-model-review/references/character-surfaces.md) to verify reversed-key response, oblique feather boundaries and imported vertex-color tints.
