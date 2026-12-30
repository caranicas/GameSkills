# Character surface review

Start with the saved model and matched clay, unlit and studio-lit views at figure, asset or portrait scale with fixed exposure and output size. For authoring and baking, use [character surface materials](../../character-surface-materials/SKILL.md).

## Locate the cause

For a [skin color cast](#repair-a-transferred-surface), compare hue as well as lightness before adjusting a shared material.

- Use [3D model review](../SKILL.md#identify-what-makes-a-mark) to distinguish form, paint and lighting. Register the illustrated facial landmarks and inspect both profiles when the key favors one side. For a suspected painted band, use the [skin lightness sampling method](#repair-a-transferred-surface).
- When a dark marking stays on the face in unlit color and disappears in clay, trace it in the active paint or projection. Inspect both sides independently. Sample clean pigment from the adjoining plane and mask up to the actual boundary on each side. Check the repair at the angle that first exposed it.
- For a muddy marking, trace its main contour, width changes and taper on the supporting surface. Test that shape with fine detail muted. If the old boundary shows through, isolate the new pigment with a local mask. Reduce overlapping bump or normal detail only where it repeats the obsolete edge. Rotate past the projection angle to catch stretched tips and check the result at viewing size before adding fine strokes.
- Smudged skin beside the hair is easy to miss at full size. Enlarge the cheek, jaw and neck next to the same crop of the drawing. Hair color blended into the skin there reads as dirt. [Resample the skin](../../character-surface-materials/SKILL.md#build-the-surface) from inside each plane, keep the plane's soft gradient and carry it to a clean, unbroken hair edge.
- When transferring facial pigment from a frontal drawing, intersect the painted skin mask with skin on the receiving model and check camera depth from the registration camera as well. Hair, a hood or a beard behind the cheek can pick up the same pigment on rotation. Check the repair from three-quarter and profile before keeping it.
- For a gaze correction, register the inner and outer corners of each eye independently. Compare where the iris sits between those corners, how much of it the lid covers and how much white shows on either side. Judge both eyes together at portrait size, head-on and from both three-quarter views. Follow the gaze and asymmetry in the art. For projected facial features, also inspect a view withheld from paint registration.

- If only one eye catches the light, compare both eyes in unlit color, then move the key with the camera fixed. Separate any painted iris fleck from the moving reflection. Inspect lid occlusion, surface normals and roughness before moving a pupil. A shadowed eye can legitimately catch less light.
- If a cheek reads as a dark stripe, compare the same crop in clay and unlit color. Look for a painted hollow doubling a cast shadow. Soften the contribution that overshoots the drawing and recheck with the key reversed.
- If hair grain appears on a lid or cheek, display the mask alone on the saved model. Check one intended patch of scalp and one excluded patch on each mesh sharing the shader. A missing attribute can leave an entire part receiving the effect.

After a sculpt change, examine the surface that moved and newly exposed skin, beard, garment or hair. Sample an old chin edge or hairline in unlit color against its adjoining plane. If the edge appears only under light, reverse the key at fixed exposure and inspect clay silhouette and contact. In unlit profile, check the underside of displaced locks and the scalp or hairline behind the ear for transferred skin pigment or a remaining painted shadow. Compare the final portrait at the intended display size.

When checking a painted likeness, compare brush width, direction and contrast against the drawing at matched scale, then return to the intended game view. Pigment from a neighboring apron strap can repeat as teal marks across a jacket. Inspect the unlit rear view for front-facing pigment on the neck. Check curl grouping at the ear and nape in clay before judging highlights. [Bram's matched clay and painted views](../../../examples/bram/paint-details.jpg)

## Review equipment materials

Render a small, matched lit and clay view before adding painted detail. When a reel reads as a smooth drum in both, check whether its winding is buried below the hub surface. When a lens reads as a flat lamp, check the recessed surround, curved tinted glass and size of the emissive core separately. Verify material appearance on a freshly imported export when procedural authoring shaders are simplified or baked.

Inspect thin trim against curved armor from the front and in profile. A flat strip can look painted on from above while its ends pass through the shell. Check the seam in clay and the exported material under the same camera.

If a detail changes the outline, forms an opening or casts a visible contact shadow in the drawing, inspect its geometry at the intended viewing distance. Under a reversed key, highlights should move while pigment boundaries stay registered. If a flush marking reads like a raised wire or needs a different representation, use [choose how to represent a detail](../../character-surface-materials/references/maps.md#choose-how-to-represent-a-detail) and recheck the result at detail and figure scale.

## Compare tones on faceted cloth and skin

Compare the spread of lightness inside the same rectangle of the drawing and the finished render, with the fabric grain on. Too much contrast between neighboring planes reads as camouflage, and too little reads as a flat sheet. Check thin light edge lines on the whole figure. Lines that look right in a close-up can read as wireframe on dark cloth.

A matching spread can still put the light and dark planes in the wrong places. Blur both pictures until the facets disappear, then compare each region, such as the chest, a shoulder or a thigh, with the same region of the drawing. Move the tones where they differ before changing the contrast.

## Decide what to keep

If a mark appears only on the reopened export, compare it with the source from the same camera. Trace it to the receiving triangles and check the baked channels for a folded UV, a seam through the marking or color leaking across an island boundary. Compare a revised layout at the same resolution before increasing texture size.

For a local repair, check the exported maps against the previous bake. Locate changed pixels on the receiving mesh, allowing for island padding. Report any changes outside the repair by channel, extent and magnitude. Verify the result after import under the original light and a reversed key; a change to a roughness channel can alter highlights even when the base color matches.

Reopen the authored or baked sibling. Check the matching views with clay, flat base color and the lit material. Inspect another angle for duplicated features, broken markings, projection bleed and misplaced reflections. Test the production atlas under a second light and at reduced resolution for seam bleed. Reopen the saved checkpoint and verify which image and UV or projection each shader input actually samples, the color spaces and any packed channel order. For a localized repair, retain the last accepted neighboring paint. If the atlas layout is unchanged, compare decoded pixels outside the edit mask, including alpha. Check the packed bytes of other protected maps and inspect the repaired boundary on the reopened model.

Reopen the editable model with scratch unavailable and verify the selected shader inputs and final appearance.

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

Set `$materialsSkill` to the `character-surface-materials` skill directory. From a background Blender process, pass the exact render-visible character collection. Repeat the collection argument for multipart sculpts. Set head fraction from the character's crown-to-sole height. The script isolates the active view layer, bypasses saved compositing and binds neutral clay to the selected material slots in memory. It renders transparent-background RGBA clay PNGs for seven body cameras and four head cameras, then records the selected objects and angles. A beauty-render shadow plane in a selected collection will affect framing, so inspect the receipt. Use the alpha channel for an outline and keep the colored renders alongside the diagnostic.

```powershell
& $blender -b $sculpt --python-exit-code 1 -P "$materialsSkill/scripts/render_clay.py" -- --out $review --collection $figure --head-fraction 0.90
```

Use the same command and a sibling output folder with `--look basecolor`, `--look material` or `--look relit` to compare the unlit Principled base color and the material under opposite studio keys. These switches retain the cameras.

## Repair a transferred surface

For a color cast, compare median color on matching cheek patches in the drawing, prior render and revision. Fix exposure and display transform. Exclude highlights, deep shadow, lips and hair. A match in lightness can still miss hue. Treat differences in a lit drawing as diagnostic clues and check unlit paint before correcting pigment. If the cast appears after saving, compare a known swatch through the image buffer, file and reopened shader to locate any second color conversion.

Test the change on one character in reversible steps. Inspect the jaw against the ears and neck, then the hands and exposed arms at full scale. Check for a pale face after reducing saturation, a new material boundary or a faded marking. Inspect shared material users before applying the correction elsewhere.

If only the exported marking bleeds, trace its triangles back to the baked channels. Separate crowded islands at a narrow rim such as the lid against the eye white. Preserve source paint coordinates and test a dedicated bake UV at the same resolution. For a local rebake on an unchanged layout, measure changes outside the repair and padding per channel. Recheck highlights under a reversed key even if base color matches.

- If two separately aligned paintings double a feature, compare the new sculpt with its native color and test a single registered donor. Preserve the donor outside the affected region. Check a distinctive marking from another angle, especially if it extends beyond the landmarks used for registration.
- If dark spots appear after joining surfaces, compare clay with unlit color. Fit a physical gap first. When clay is clean, inspect bake rays and transfer compatible donor samples by surface position and normal. Match edge depth, normals and pigment under a second light.
- Protect boundaries in the projection. Select donors from inside each visible region and fill UV gutters with that region's color. A projecting part may need its own chart and an occlusion mask on the receiving surface. Check for background color on grazing edges and bands caused by repeatedly sampling a clamped border.
- After a UV edit, refresh the active layer handle and check for overlapping triangle interiors at the delivery resolution. When moving color between image buffers, vertex attributes and PNGs, pass a known swatch through the final shader to check its color space.

On a reshaped jaw, check whether a pale stripe stays along the underside in unlit color. Sample the surrounding cheek skin and feather the correction through the turn under the chin. Moderate the old stripe while retaining the pigment transition into the neck. Exclude the lip roll, teeth and mouth opening. Compare the unlit profile with the same view under two opposing lights before deciding how much of the original pigment to keep.

For a suspected false shadow, show the drawing, previous render and revision on the same grayscale scale. Measure median CIELAB lightness (L*) in small registered skin patches and record their positions. Compare the shadow to nearby skin in the same view to distinguish a contrast error from overall exposure. Keep the studio exposure fixed. Inspect unlit pigment and reverse the key to distinguish painted bands, surface folds and cast shadows; check both sides separately before adjusting a material.

A lightness sample describes only the patch it covers. If the jaw value is close but a colored rim still catches the eye, sample the rim itself and the adjoining plane in color. Inspect both profiles for a shift in hue or saturation. Sample adjoining unlit pigment from the same character and material, feather it across the affected plane, and check the result in studio light at portrait size.

For a tint that appears only after import even though the baked atlas looks right, compare an atlas swatch with the engine's unlit base-color output on the same surface. If the shader multiplies the texture by vertex color, inspect the color attribute on each material section, including sections with no authored colors and meshes where a translucent attachment shares geometry with an opaque surface. Test a neutral white multiplier on the affected opaque section while leaving intentional tints in place. Reimport and compare both sections, checking eyes from both sides with glasses or lenses visible and hidden when present.

After packing a small feathered color repair, inspect the feather at the oblique camera that exposed the original bleed. A brown or pale halo at the boundary can come from unrelated RGB left under transparent texels.
