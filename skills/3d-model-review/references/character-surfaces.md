# Character surface review

Start with the saved model and matched clay, unlit and studio-lit views at figure or portrait scale. For authoring and baking, use [character surface materials](../../character-surface-materials/SKILL.md).

## Locate the cause

For a [skin color cast](#repair-a-transferred-surface), compare hue as well as lightness before adjusting a shared material. If a marking looks muddy, mute fine detail and trace its main contour, width changes and taper. Check whether bump or normal detail still follows the obsolete edge.

- Use [3D model review](../SKILL.md#identify-what-makes-a-mark) to distinguish form, paint and lighting. Register the illustrated facial landmarks and inspect both profiles when the key favors one side. For a suspected painted band, use the [skin lightness sampling method](#repair-a-transferred-surface).
- When a dark marking stays on the face in unlit color and disappears in clay, trace it in the active paint or projection. Inspect both sides independently. Sample clean pigment from the adjoining plane and mask up to the actual boundary on each side. Check the repair at the angle that first exposed it.
- When transferring facial pigment from a frontal drawing, inspect an angle withheld from registration and verify the painted skin mask and camera depth on the receiving model. Hair, a hood or a beard behind the cheek can pick up the same pigment on rotation. Check the repair from three-quarter and profile before keeping it.
- For a gaze correction, register the inner and outer corners of each eye independently. Compare where the iris sits between those corners, how much of it the lid covers and how much white shows on either side. Judge both eyes together at portrait size, head-on and from both three-quarter views. Follow the gaze and asymmetry in the art. For projected facial features, also inspect a view withheld from paint registration.

After a sculpt change, examine the edited area and newly exposed skin, beard, garment or hair. Inspect the underside of displaced locks and the scalp behind the ear in unlit profile. Reverse the key at fixed exposure to distinguish pigment left on the old hairline from the new contact shadow.

When checking a painted likeness, compare brush width, direction and contrast against the drawing at matched scale, then return to the intended game view. Pigment from a neighboring apron strap can repeat as teal marks across a jacket. Inspect the unlit rear view for front-facing pigment on the neck. Check curl grouping at the ear and nape in clay before judging highlights. [Bram's matched clay and painted views](../../../examples/bram/paint-details.jpg)

## Review equipment materials

Render a small, matched lit and clay view before adding painted detail. When a reel reads as a smooth drum in both, check whether its winding is buried below the hub surface. When a lens reads as a flat lamp, check the recessed surround, curved tinted glass and size of the emissive core separately. Verify material appearance on a freshly imported export when procedural authoring shaders are simplified or baked.

Inspect thin trim against curved armor from the front and in profile. A flat strip can look painted on from above while its ends pass through the shell. Check the seam in clay and the exported material under the same camera.

## Decide what to keep

Reopen the authored or baked sibling. Check the matching views with clay, flat base color and the lit material. Inspect another angle for duplicated features, broken markings, projection bleed and misplaced reflections. Test the production atlas under a second light and at reduced resolution for seam bleed. Reopen the saved checkpoint and verify which image and UV or projection each shader input actually samples, the color spaces and any packed channel order. For a localized repair, retain the last accepted neighboring paint. If the atlas layout is unchanged, compare decoded pixels outside the edit mask, including alpha. Check the packed bytes of other protected maps and inspect the repaired boundary on the reopened model.

Reopen the editable model with scratch unavailable and verify the shader inputs and final appearance.

When a new chin or cheek develops a second edge, compare the earliest clean clay capture with the current mesh. If an earlier local surface and its split normals already describe the feature, recover them by verified vertex correspondence and retain the current painted feature. Reopen and compare the original, recovered and relit portraits before keeping an added overlay.

Record the source, symptom, changed region or map, before/after evidence and keep/revise decision. Rate shape and surface quality separately when they disagree. Keep a visible texture regression open even when the silhouette is close.

## Check individual map channels

| Surface input | Useful check |
| --- | --- |
| Base color | Under an emission shader, check for duplicated features, erroneous highlights, baked shadows and gray edges. |
| Roughness | Rotate a broad key across cloth, skin, brushed hardware and leather. The response should follow the surface. |
| Metallic | Isolate the channel. Inspect hardware in profile and oblique views. |
| Tangent normal | Check the exported target's tangent basis and green-channel convention under opposite lights. Large silhouette errors require geometry. |
| Ambient occlusion / packed mask | Inspect each unpacked channel. Confirm the receiving shader interprets the packed texture as linear data. |

## Render a neutral diagnostic

Set $materialsSkill to the character-surface-materials skill directory. From a background Blender process, pass the exact render-visible character collection. Repeat the collection argument for multipart sculpts. Set head fraction from the character's crown-to-sole height. The script isolates the active view layer, bypasses saved compositing and binds neutral clay to the selected material slots in memory. It renders transparent-background RGBA clay PNGs for seven body cameras and four head cameras, then records the selected objects and angles. A beauty-render shadow plane in a selected collection will affect framing, so inspect the receipt. Use the alpha channel for an outline and keep the colored renders alongside the diagnostic.

```powershell
& $blender -b $sculpt --python-exit-code 1 -P "$materialsSkill/scripts/render_clay.py" -- --out $review --collection $figure --head-fraction 0.90
```

Use the same command and a sibling output folder with `--look basecolor`, `--look material` or `--look relit` to compare the unlit Principled base color and the material under opposite studio keys. These switches retain the cameras.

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

After packing a feathered repair, inspect the oblique camera that showed the bleed. A color halo at the boundary can come from unrelated RGB under transparent texels.
