---
name: character-sculpt-review
description: Review saved Blender character sculpts against their turnarounds. Use for seven-view silhouette overlays and scoring, likeness, clothing facets, worn fit and full-body review.
---

# Character sculpt review

Use the [game art reference selection guide](../game-art-reference-selection/SKILL.md) for reference roles and source locations. Apply the shared [3D model review](../3d-model-review/SKILL.md) method to the current editable character.

## Establish the reference

Identify the editable working sculpt, rigged or exported derivatives, original character art, owner-selected turnaround and accepted reference model for the character set. Use the approved design and art direction for identity, the chosen turnaround for construction and painted detail, and the accepted reference model for the scale of planes and shading. Use each character's own art to choose the pose, proportions, silhouette, clothing and accessories. Apply a diagnostic only when a visible feature or reported defect calls for it. Put the exact filenames in the experiment log. When similarly named Blender windows disagree, inspect their on-disk paths and the reference images packed into each file.

Confirm which turnaround the saved model used. Use facing landmarks to check whether two nominal side views depict the same side before treating both sides as covered. Check for an existing owner-selected high-detail portrait and turnaround before commissioning new art. Record which view governs each feature and which views are drafts. When the target is genuinely unresolved, settle it with the owner. Treat illustrated poses as individual drawings. Register crops with landmarks visible in both images and preserve aspect ratio. If a side illustration shows overlapping forms at different depths, match the depicted camera angle.

## Assess a saved pass

Use [original game character](../original-game-character/SKILL.md#refine-a-scoped-feature) for the revision procedure. Start the review with its visible prediction and protected landmarks.

1. For full-figure changes, run the [seven-view overlay and stopping check](references/seven-views.md) at blockout and after each shape pass. For a local change, keep the original full figure beside the detail crop. A high overlap can hide a lost smile, changed gaze or broken grip.
2. For facial changes, compare the turnaround, previous sculpt and saved revision in grayscale at portrait size. Follow the cheek shadow around the chin into the throat in both profiles. A secondary edge that runs past its intended endpoint can cut a groove beside the mouth. Check the lit three-quarter view against the drawing. Before presenting a face, inspect every place where hair ends against skin or a brow at full resolution. Use front, three-quarter and slightly from above views, both lit and in side-lit clay. Hair that stops short leaves a lit sliver of skin, and a brow or other overlay should sit nearly flush with the skin. See [hair and brow joins](references/sculpt-diagnostics.md#a-lit-sliver-appears-where-hair-meets-a-brow). Compare major clothing folds and planes in clay and studio light at full-figure scale. Review the side and rear when an attachment moves. The [character comparison tool](references/review-tool.md) handles saved Blender files.
3. For full-figure or limb changes, follow the [hands and feet review](../game-art-reference-selection/SKILL.md#review-hands-and-feet) on the selected drawings and saved comparison renders. For arm changes, trace the front elbow crease and the point at the back in profile. Compare the [thumb and fingers](references/sculpt-diagnostics.md#the-thumb-looks-detached-or-the-fingers-pinch) at three quarters, especially when the hand overlaps the body. Rotate the sculpt to resolve joins and contact hidden in the matched view.
4. Inspect an outline or concealed attachment in profile and from behind. A strap that meets a bag in front can end in midair in back. Use clay when paint hides the join. Check clothing revealed by a prop against the unobstructed drawings. For every glowing mark, tattoo or gem near clothing, confirm what it belongs to and [follow it from skin onto cloth](references/sculpt-diagnostics.md#a-mark-runs-from-skin-onto-clothing), even when the front matches the drawing.
5. Record a gain or regression, its evidence, and the keep or revise decision. If a crease or lost expression appears, compare against the previous geometry with paint and lighting fixed. If repeated corrections move the defect instead of resolving it, compare a local continuous replacement with the last sound baseline.
6. For self-review, carry the observed issue into a correction pass and repeat the affected views. For a requested review, report the findings with the full frame and a readable crop. When the owner accepts one region and rejects another, record both and use the accepted region as the next baseline.

When authoring a whole-character likeness pass, recheck each saved revision against the approved comp in a matched full-figure view and in the detail views needed to judge likeness. Check the hair, facial expression and pigment, chin and neck, bust, arms and visible hands together, including areas outside the latest edit. Correct visible discrepancies within scope and repeat the whole-character comparison before presenting a pass. If further correction needs an owner decision, show the specific discrepancy and evidence so the owner can decide how to proceed.

### Character review deliverables

For a batch, run the [local or batch revision checks](../3d-model-review/SKILL.md#review-a-local-or-batch-revision) against each figure's baseline and keep the best visually sound revision per figure. Identify which figures received local fixes, broader revisions or no change, and label a revised sculpt separately from a new build. Label the sculpt and the mesh and clip used in any motion preview separately when their revisions differ, and repeat the motion check once the revised mesh is bound and imported.

Lead each review with an uncropped crown-to-sole front comparison. Put the character's turnaround on the left, the immediately preceding checkpoint in the middle and the saved revision on the right. Match scale, camera, exposure and ground line across the sculpt renders. Leave a small margin above the hair and below the shoes.

Follow with matched front, three-quarter and profile portraits. Include the opposite side when it reveals a different attachment or silhouette. For each owner-reported defect, include a readable crop from the reported angle and a corresponding clay or unlit check where it distinguishes a shape defect from a paint defect. Include a three-quarter and back view of the full figure for the outfit review. Link the editable Blender file. Record the exact checkpoint, the visual result and the remaining discrepancy alongside its boards.

Use the [sculpt diagnostics](references/sculpt-diagnostics.md) to choose a test for the observed symptom. When successive sculpts overshoot the same feature in opposite directions, use [both revisions to recover local relief](references/sculpt-diagnostics.md#a-correction-went-from-too-prominent-to-too-flat). [Bram’s smile study](../../examples/bram/smile-clay.jpg) shows the same expression in front, three-quarter and profile clay views.

When painted facial detail makes a sculpt look strange, compare the neutral-clay head and a height-aligned silhouette with the drawing before judging shape. Use the [character surface review](../3d-model-review/references/character-surfaces.md) for paired unlit and relit checks. Record geometry and surface judgments separately if their quality differs.

## Review wearable equipment across the character set

Anchor asymmetric details to the wearer's side and name the view that resolves any disagreement between drawings. Check the rim, opening, hose endpoints and paired parts in a real rotation. An illustration of a worn item establishes its intended appearance. Mount the actual model on the actual dressed sculpt to judge clearance. Use the character set's size extremes and keep the same rigid hardware dimensions where the design calls for a common module. Fit the straps and attachment positions around clothing. Inspect the places where flexible parts meet rigid ones, then check head turns and moving joints on the animated rig when available. Record which bodies and poses were actually tested.

Look at each device from the front, side and back, standing and crouched, because the front view hides elbow faults. If mechanical fingers seem to bend backward, check whether the palm was mounted as the back of the hand. If the elbow looks wrong in profile, check the sleeve and hinges against the [elbow fit](../original-game-character/SKILL.md#fit-worn-equipment).

For closed gloves or footwear, inspect the silhouette with the underlying hands or shoes visible first. Follow a fingertip or toe to its endpoint on the mounted mesh. A wrist socket can look aligned while the two sets of fingers diverge below it. If a closed glove replaces the hand, retain the fitted glove, the exact sculpt revision, and a reproducible visibility mask. Inspect neighboring clothing with the mask applied. Connected hand geometry below the cuff makes a safer selection than a box around a hanging hand beside a trouser pocket.

When assembling a fit scene from an existing Blender file, list the dressed meshes in its active view layer first. Appending every datablock with a matching name can also bring in orphaned or superseded parts. Use the verified scene membership for the comparison and any visibility mask.

## Review the runtime derivative

Evaluate triangles, material regions and image usage at the intended on-screen size and simultaneous character count. Count the selected figure without reference meshes, hidden studies and the render stage. Compare the runtime derivative with the editable sculpt. Use runtime evidence for performance claims.

For an animated character, reproduce an in-game pose that strains the edited area. Record the clip, frame and camera alongside the rest pose. Use the [runtime delivery checks](references/runtime-delivery.md) to trace a deformation through the exported mesh and review performance at handoff.

## Close a checkpoint

Save and reopen the editable file, confirm the intended scene and packed references, and inspect its opening view. Frame the whole figure when delivering body work. Update the current comparison and model link together. Keep temporary diagnostic images in item scratch. If claiming success for protected geometry, compare the corresponding mesh and transform data. Scope manifold, face-area and pose checks to the surfaces actually tested.

Record which visual changes were approved, the exact file, the comparison images and any remaining discrepancies. Track rigging, animation, export and in-game testing separately.

For a character-set milestone, preserve the accepted first-pass file and its hash when it is the baseline for the next target. Match every final file to its own color and clay captures. Reopen it and verify the exact turnaround bytes inside the scene. Record per-character residuals alongside the visual estimate.
