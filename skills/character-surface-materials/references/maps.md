# Authoring and baking maps

| Surface input | Source and Blender setup | Useful check |
| --- | --- | --- |
| Base color | Paint local pigment on the production UVs or bake a reviewed source graph. Use sRGB for the image and connect Color to Base Color. | Under an emission shader, check for duplicated features, erroneous highlights, baked shadows and gray edges. |
| Roughness | Paint a scalar response per material region. Load as Non-Color and connect to Roughness. | Rotate a broad key across cloth, skin, brushed hardware and leather. The response should follow the surface. |
| Metallic | Use a material value or a painted ID for exposed metal. Load as Non-Color. Mask adjacent dielectric surfaces, including those visible through openings. | Isolate the channel. Inspect hardware in profile and oblique views. |
| Tangent normal | Bake real high-to-low surface differences with a tested cage or paint a small coherent detail normal. Use Non-Color through a Tangent Space Normal Map node with the matching UV set. | Check the exported target's tangent basis and green-channel convention under opposite lights. Large silhouette errors require geometry. |
| Ambient occlusion / packed mask | Bake localized self-occlusion when the target uses it. Keep it available separately from base color. Channel-pack only to a confirmed material contract. | Inspect each unpacked channel. Confirm the receiving shader interprets the packed texture as linear data. |

For directional illustrations, correct cast shadows and strong key-side highlights locally before projection. Protect graphic marks the character relies on for recognition. Check major planes in clay so they survive a light change. Where a thin foreground part crosses another surface, isolate their paint regions.

## Render a neutral diagnostic

From a background Blender process, pass the exact render-visible character collection. Repeat the collection argument for multipart sculpts. Set head fraction from the character's crown-to-sole height. The script isolates the active view layer, bypasses saved compositing and binds neutral clay to the selected material slots in memory. It renders transparent-background RGBA clay PNGs for seven body cameras and four head cameras, then records the selected objects and angles. A beauty-render shadow plane in a selected collection will affect framing, so inspect the receipt. Use the alpha channel for an outline and keep the colored renders alongside the diagnostic.

```powershell
& $blender -b $sculpt --python-exit-code 1 -P "$skill/scripts/render_clay.py" -- --out $review --collection $figure --head-fraction 0.90
```

Use the same command and a sibling output folder with `--look basecolor`, `--look material` or `--look relit` to compare the unlit Principled base color and the material under opposite studio keys. These switches retain the cameras.

## Bake reviewed Principled inputs

Select an explicit destination UV atlas and inspect islands for unwanted overlap. If the source graph samples UVs implicitly, give those nodes an explicit source UV before changing the active UV set. Where a source graph mixes several shaders, choose how to represent that mix in the destination material first. For multiple objects sharing an atlas, assign their islands and bake a combined working mesh or use a multi-object bake designed to preserve previous contributions.

The helper below handles one mesh with directly connected Principled surfaces. It bakes the authored inputs through emission into independent PNGs with padded seams. It creates no replacement material in the source Blender file. Set resolution from the detail the player will actually see. A small metal mask may use the same atlas as other inputs when the target will pack them together.

```powershell
& $blender -b $sculpt --python-exit-code 1 -P "$skill/scripts/bake_surface.py" -- --object $mesh --uv $atlasUV --out $mapFolder --name $character --size 2048 --maps basecolor roughness metallic
```

In a sibling Blender file, bind each resulting image to its corresponding Principled input through an explicit UV Map node. Pack the images if that file will travel. Reopen it, inspect UV seams and compare its render to the authored graph. Baking preserves incorrect pigment as faithfully as correct pigment. Use the visual proof to decide whether a change belongs in paint, UVs, geometry or lighting.

## Repair a transferred surface

For a color cast, compare median color on matching cheek patches in the drawing, prior render and revision. Fix exposure and display transform. Exclude highlights, deep shadow, lips and hair. A match in lightness can still miss hue. Check unlit paint before correcting pigment. If the cast appears after saving, compare a known swatch through the image buffer, file and reopened shader to locate any second color conversion.

Test the change on one character. Inspect the jaw against the ears and neck, then the hands and arms at full scale. Check for a pale face, a new material boundary or a faded marking. Inspect shared material users before applying the correction elsewhere.

If only the exported marking bleeds, trace its triangles back to the baked channels. Separate crowded islands at a narrow rim such as the lid against the eye white. Preserve source paint coordinates and test a dedicated bake UV at the same resolution. For a local rebake on an unchanged layout, measure changes outside the repair and padding per channel. Recheck highlights under a reversed key even if base color matches.

- If two separately aligned paintings double a feature, compare the new sculpt with its native color and test a single registered donor. Preserve the donor outside the affected region. Check a distinctive marking from another angle, especially if it extends beyond the landmarks used for registration.
- If dark spots appear after joining surfaces, compare clay with unlit color. Fit a physical gap first. When clay is clean, inspect bake rays and transfer compatible donor samples by surface position and normal. Match edge depth, normals and pigment under a second light.
- Protect boundaries in the projection. Select donors from inside each visible region and fill UV gutters with that region's color. A projecting part may need its own chart and an occlusion mask on the receiving surface. Check for background color on grazing edges and bands caused by repeatedly sampling a clamped border.
- After a UV edit, refresh the active layer handle and check for overlapping triangle interiors at the delivery resolution. When moving color between image buffers, vertex attributes and PNGs, pass a known swatch through the final shader to check its color space.

On a reshaped jaw, check whether a pale stripe stays along the underside in unlit color. Sample the surrounding cheek skin and feather the correction through the turn under the chin. Moderate the old stripe while retaining the pigment transition into the neck. Exclude the lip roll, teeth and mouth opening. Compare the unlit profile with the same view under two opposing lights before deciding how much of the original pigment to keep.

For a suspected false shadow, show the drawing, previous render and revision on the same grayscale scale. Measure median CIELAB lightness (L*) in small registered skin patches and record their positions. Compare the shadow to nearby skin in the same view to distinguish a contrast error from overall exposure. Keep the studio exposure fixed. Inspect unlit pigment and reverse the key to distinguish painted bands, surface folds and cast shadows; check both sides separately before adjusting a material.

A lightness sample describes only the patch it covers. If the jaw value is close but a colored rim still catches the eye, sample the rim itself and the adjoining plane in color. Inspect both profiles for a shift in hue or saturation. Sample adjoining unlit pigment from the same character and material, feather it across the affected plane, and check the result in studio light at portrait size.

For a tint that appears only after import, compare an atlas swatch with the engine's unlit base-color output on the same surface. If the shader multiplies the texture by vertex color, inspect the color attribute on each material section, including sections with no authored colors. Test a neutral white multiplier on the affected opaque section while leaving intentional tints in place. Reimport and compare both sections.

## Choose how to represent a detail

If the detail changes the outline, forms an opening or casts a visible contact shadow in the drawing, inspect its geometry at the intended viewing distance. If a flush marking looks like a raised wire, try local pigment and shallow height on the supporting surface. Check the result at detail and figure scale.

Use a repeating pattern only where the reference surface has a recurring grain. Place distinctive marks and asymmetric wear on their own UVs. Keep broad changes of plane in the sculpt and use tangent normals or height for smaller changes supported by the art. Under a reversed key, highlights should move while pigment boundaries stay registered. Reopen the saved file and verify the sampled images, UVs and color spaces.

When packing a small feathered color repair, fill the RGB underneath its entire alpha transition with the intended local material color. Unrelated RGB left under transparent texels may interpolate into a brown or pale halo on a dark lock. Inspect the feather at the oblique camera that exposed the original bleed.
