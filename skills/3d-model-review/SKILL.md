---
name: 3d-model-review
description: Review an individual 3D asset or assembly against its design. Diagnose silhouette, scale, fit, surface defects and deformation in saved models and runtime instances.
---

# 3D model review

Inspect the saved asset against its reference at the intended size. For a revision, compare the same views of the prior version and check the features meant to stay unchanged. For review-only requests, report the evidence without editing. Use [3D scene review](../3d-scene-review/SKILL.md) for framing, lighting and placement across a scene.

## Nine-view display

For a full-model review, render the saved model in a labeled 3 × 3 sheet. Start at the front and orbit a level orthographic camera in seven equal steps of 360°/7 (about 51.43°). Follow the seven distinct positions with a true top view and underside view, both with the model's front toward the top of the panel. Keep the pose, center, scale and exposure consistent, with room for extremities and carried props. Hide staging that covers the underside and light the bottom surfaces clearly. Inspect the nine panels at full size and keep any exact profile, rear or portrait comparison needed to judge a specific feature.

For a close-up from underneath or behind, pull back along the same camera axis until a familiar landmark and the adjoining parts are visible. Mark the crop on that wider render and show the two together. Check the visible mesh or its rig label before naming the character's left or right side.

## Fit the form

For full-body characters use the [seven-view silhouette workflow](../character-sculpt-review/references/seven-views.md). Compare the assembled figure and each defining mass at matched scale. Measure the peak, widest section, intermediate widths and where each edge turns. Equal height and width can hide the wrong taper. Inspect the gaps between limbs and the outline of carried equipment before detailing, and recheck the silhouette when adding hair, clothing or other layers.

Start from the current editable model and the reference that governs the feature. Reproduce the reported angle and choose a second view that reveals depth or overlap. Register the views with shared landmarks and uniform scale. A drawing can shift the pose between views, so use stable landmarks on the part being fitted.

When fitting separately authored parts, review the assembled silhouette early. Follow a visible feature across the join in the drawing and the posed model. If the feature stops at a straight ledge, inspect both mesh boundaries and any end cap. If the surface is continuous but a patch looks bare, count the visible layers in the drawing and trace their roots, tips and overlap around the turn. Check their seating from a low or rear angle and with the joint bent.

Use the project's reference priorities. A paintover can locate a correction, an isolated part can show its taper, and a section can explain what sits underneath. If the available art leaves a consequential choice unresolved, flag it before reshaping the asset.

For a silhouette correction, align plain shaded front and exact profile renders to the available drawings using stable landmarks outside the edit. Keep that registration for the previous and revised renders. Overlay the contours and follow the edge between landmarks, including its turns. Use the owner's oblique angle to check overlap and a stress pose for a moving joint. If several primary masses miss their defining views, compare a fresh editable blockout against the existing construction before refining details. For surfaces inside a correct outer contour, use the [plane and junction diagnostics](../character-sculpt-review/references/sculpt-diagnostics.md#the-outline-fits-but-the-surface-reads-flat).

Identify the surface that makes the visible edge. For example, a lid can look too thick because the gasket beneath it protrudes. Inspect the cross-section and the fit to the housing before reducing the lid. Shape the planes that define the silhouette and carry their transitions into adjacent surfaces. Preserve the sharp or soft edges called for by the design.

For a proportion check, place the same grid over the drawing and the matched orthographic render. Align the ground line and one stable upper landmark using uniform scale. Compare the front and rear contours on the same grid rows. When a raised layer should meet its support at one end, trace where the reference shows clearance and where contact begins. If only the end floats, fit its inner edge to the support and preserve the outer thickness through the turn. Inspect the gap in profile and the overlap from behind or at an oblique angle; a light slit can be visible in one view even when the other reads as solid.

When another crease branches off an intended seam, [compare the depth and slope of both faces](../character-sculpt-review/references/sculpt-diagnostics.md#a-flush-joint-casts-a-second-crease).

After changing a rim or crease, follow it to both ends and check the neighboring surface. Compare the two sides from oblique views, especially where several edges converge. A well-shaped brow can still leave a [pinched outer lid](../character-sculpt-review/references/sculpt-diagnostics.md#the-outline-fits-but-the-surface-reads-flat).

## Identify what makes a mark

If a saved model looks right but its game version differs, [isolate the first stage where shading changes](../character-sculpt-review/references/runtime-delivery.md#verify-the-receiving-engine) before editing the sculpt.

For an animated or emissive surface that reads flat, hold the camera and flow time fixed and lower the emission. Inspect the outline, ground contact and broad folds in grazing light. Restore the emission and watch whether moving highlights reveal those planes. Compare the revised effect at the player camera before using a close-up to judge fine detail.

Capture the previous model and revision from the same camera with matched light, exposure and display transform. For an ambiguous crease, stripe or shadow, keep the camera, exposure and fill fixed and reverse the key light. Watch whether the edge moves, then inspect neutral clay and unlit base color from that camera. Part of a stripe may move with the shadow while a painted edge stays in place.

Label the finished view **Studio light** and use it to judge the intended appearance against the reference. When showing diagnostic views, use the same camera and label them **Neutral clay** and **Unlit base color**. A shadow that disappears in unlit color can be part of the intended form. Check whether its edge follows the drawing before editing it out of the sculpt or painting it back into the surface.

| Observation | What to inspect |
| --- | --- |
| The ridge or dent persists in neutral clay | Check the silhouette, surface normals and intersections around the edge. An oblique view can reveal which part casts the shadow. |
| A stripe or highlight persists in unlit base color | Inspect the pigment, UVs and projection boundaries on the visible surface. |
| The same crease appears in clay and unlit color | [Check for overlapping causes](../character-sculpt-review/references/sculpt-diagnostics.md#a-small-defect-appears-in-a-crop). Compare the two edges again after correcting the form. |
| Skin or background shows through a strap or panel in jagged triangles | Check for faces that point inward before moving the part. In a closed piece, recalculate the facing and compare. One-sided materials hide those faces from outside. |
| The mark appears only in the lit material | Disable the normal map and bump separately, then together. If the mark remains, move the key and check contact shadows, roughness and reflections. |

For a suspected false shadow, compare grayscale values in the affected patch and on an adjoining plane of the same material. Balanced light helps when the key favors one side. Return to color and inspect the actual edge for a hue or saturation shift even when the values agree.

For character, equipment and prop paint, UV projection, bakes and export comparisons, use [character surface review](references/character-surfaces.md).

## Recheck the finish on the new shape

Choose how to build a detail by what it contributes at the intended scale. Use geometry where the detail breaks the outline, opens a gap or casts a distinct contact shadow. For a shallow relief or a flush marking, test a normal map or local pigment on the supporting surface. When projecting from reference art, mask overlapping parts and rotate away from the projection camera to inspect the result and adjoining surfaces for stray marks.

After reshaping a textured part, inspect both the surface that moved and the surface it uncovered. Rotate past the original camera to see the underside, newly exposed surfaces and the former contact line. Look for stretched paint, a seam, or pigment that still describes the old contour. Where a repair is needed, sample clean local color from the same material, protect the boundary and check it in unlit color and studio light. For a bare-metal or glossy finish, check the highlight across the reshaped edge as the light moves.

After a rebuild, carry forward the approved treatment, including controlled lighting normals, palette boundaries and protected optical features where the design uses them. If a stylizing filter is part of the finish, compare the same view with it disabled and enabled.

Before presenting a revision, inspect the saved candidate at its intended viewing distance in both the reported angle and the angle most likely to expose a regression. Use the last accepted shape as the baseline for neighboring features. If a cleaner front introduces a step, flattens the side or opens a gap, revise it and repeat those views. Keep the comparison tied to the saved editable version, showing the drawing, previous shape and candidate at the same scale. Record any remaining discrepancy or tradeoff that matters for the next pass or needs an art decision.

## Check the fit in motion

Play the dressed figure through approach, accent, hold, recovery and the transition into and out of each gesture at the intended camera and playback speed. Sample consecutive frames at a stated cadence through the largest displacement and the handoff to the next pose. Compare peak hand displacement, planted contact drift and the handoff pose with the intended next pose. Inspect the frames around each peak, including a side view when depth is ambiguous. A smooth wrist path can still hide the face, cross the torso, pass through clothing or swing a supported prop off the floor.

Separate joint motion from surface deformation. If a joint jumps, inspect the interpolated path. If joints move smoothly while fabric stretches or a sleeve jumps, trace the strained vertices and their weights. Check distinct poses that load the same area, including crouches, seated poses and reactions. Record the mesh or model revision, clips, camera and sample interval or timestamps actually sampled; a still pose check covers only that moment.

When reviewing an animated surface with attached effects, follow one identifiable patch through several frames. Check where the bright base meets the surface, where the tip separates, and where the detached material travels when the source moves on. Use the same camera and trigger time for both versions so differences in perspective or playback phase cannot hide slipping or synchronized motion.

For a moving assembly, choose a pose that separates parts that touch at rest and puts the greatest visible strain on the joint. Follow the same surface from rest into that pose. An intact glove can travel with the wrong limb while every bone reaches its expected position. Follow both ends of a strap or a long cloth edge spanning both legs as the joint bends; watch which surface each end belongs to and whether the neighboring panel stretches before changing its weights.

When a closed mouth line continues into overlapping cheek plates, trace it on both closed- and open-mouth drawings. Mark where the lips separate and where the line continues across the fixed cheek. Fit the two surfaces at closure, then open the jaw and turn the head to check which piece carries each section.

Save the clip, frame or timestamp and keep the original camera and pose for the before-and-after comparison. If a dark seam hides the contact, add a side or rear view with neutral material and enough fill light to read both surfaces. Check the neighboring panel after the repair; correcting the joint can move the distortion into its support.

### Scan every frame for seams and contacts

A held pose can look sound while the frames around it tear. For a rigged figure, measure every whole frame of every clip with a script and look at the worst frame of each kind:

- **Tear:** two corners at the same spot, on surfaces meant to stay joined, that come apart. Give both the same weights.
- **Gap:** an open edge, such as a collar, cuff or hem, that lifts away from the part it rests on. A sleeve edge lifting with the arm is natural. A visible hole is not.
- **Stretch:** an edge that grows far beyond its rest length. Soften the weights if one spike causes it.
- **Contact:** hands, legs or hair passing into cloth, tested over the whole surface and not only at the corners.
- **Slip:** skin, or a mark on the skin, that comes through the garment over it. List every face the garment is meant to cover, including any already showing at rest. In each frame, cast short rays outward from many points on each listed face, right up to its corners, and flag any point the cloth does not cover. A test of face centers can miss a corner. Skin that shows because a loose hem or sleeve moved aside is natural. If skin comes through the cloth, take out that hidden face only when no clip exposes it naturally and it lies deeper than the strip of skin kept under the garment's edge. Otherwise adjust the cloth or its weights. Then repeat the scan.

Report the clip, frame, place and distance. If the motion itself forces the fault, list the clip for new motion and leave the accepted shape alone.

## Review a local or batch revision

Compare each saved asset with its prior version and protected regions. After deformation, inspect for collapsed or flipped faces, changed normals and movement outside the intended region. If successive edits lose an accepted feature, compare a local correction on the last version that preserved it before carrying over other changes.

- Inspect joined rims through the endpoint in an oblique view. A lash line can hide a folded eyelid corner from the front. Look for faces doubling back or pinching together. Compare any adjusted spacing with the original opening.
- Under moving light, check that a continuous facet reads as one plane and its defining edges remain visible. If little triangles fragment the surface, check their depths. If smoothing flattened the form, locate the missing plane break.
- Sample the midpoint of wide limb turns. A normalized linear blend between nearly opposing limb directions can flip even when both endpoint poses read correctly.

For full character reviews, saved-sculpt comparison boards and runtime export checks, use [character sculpt review](../character-sculpt-review/SKILL.md) and its [runtime delivery checks](../character-sculpt-review/references/runtime-delivery.md).

When the symptom follows a playable route or only appears in the runtime scene, use [Focused Game Playtest Audits](../game-playtest-audits/SKILL.md) to record the build, route and observable evidence. Use its technique index in review mode when the comparison needs to isolate a scene or rendering decision.
