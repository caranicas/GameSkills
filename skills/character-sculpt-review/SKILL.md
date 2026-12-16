---
name: character-sculpt-review
description: Refine Blender character sculpts against their turnarounds. Use for seven-view silhouette overlays and scoring, likeness, clothing facets, worn fit and full-body review.
---

# Character sculpt review

Use the [game art reference selection guide](../game-art-reference-selection/SKILL.md) for reference roles and source locations. Apply the shared [3D model review](../3d-model-review/SKILL.md) method to the current editable character.

## Establish the reference

Identify the editable working sculpt, rigged or exported derivatives, original character art, owner-selected turnaround and accepted roster sculpt. Use the approved design and art direction for identity, the chosen turnaround for construction and painted detail, and the accepted roster model for the scale of planes and shading. Use each character's own art to choose the pose, proportions, silhouette, clothing and accessories. Apply a diagnostic only when a visible feature or reported defect calls for it. Put the exact filenames in the experiment log. When similarly named Blender windows disagree, inspect their on-disk paths and the reference images packed into each file.

Check the turnaround itself before fitting the mesh. Check for an existing owner-selected high-detail portrait and turnaround before commissioning new art. Record which view governs each feature and which views are drafts. When the target is genuinely unresolved, settle it with the owner. Treat illustrated poses as individual drawings. Register crops with landmarks visible in both images and preserve aspect ratio. If a side illustration shows overlapping forms at different depths, match the depicted camera angle.

## Make and assess a pass

For full-figure shape work, run the [seven-view overlay and stopping check](references/seven-views.md) at blockout and after each shape pass. For a local correction, keep the original full figure alongside the detail crop. A high overlap can hide a lost smile, changed gaze or broken grip.

1. Pick the feature that most affects recognition at portrait or figure size. State one visible prediction and identify the facial or costume landmarks that should retain their shape.
2. Save a candidate in item scratch from the last kept file. Isolate one change or a coupled group. Include neighboring geometry when it controls the same visible edge or expression. Capture an intermediate if it will explain which part helped.
3. For facial passes, compare the turnaround, previous sculpt and revision in grayscale at portrait size. Follow the shadow from the cheek around the chin and into the throat in both profiles. Inspect any groove that interrupts the broad turn in the drawing. For every character, give the clothing its own faceting pass. Compare the major folds and fabric planes in clay and studio light at full-figure scale. Review the side and rear when an attachment moves. The [character comparison tool](references/review-tool.md) handles saved Blender files in the background.
4. For a requested two-pass self-review, inspect the first save against the art, identify a specific gain and regression, and carry that decision into the second pass. Keep both saves and matched renders in scratch until the review decision. Include an uncropped portrait or crown-to-sole view alongside the close-up. A local file link is useful for the editable source. Record the source, candidate, prediction, observed gain or regression, keep/revise/discard decision and image path. If the owner accepts one region and rejects another, record both decisions and use the accepted region as the baseline for the next edit. Match the new comparison to the view where the owner saw the problem. When a trial mesh change introduces a crease or breaks an expression, isolate it against the previous geometry with the same paint and light. Revert the trial if the original surface carries the intended expression more clearly.
5. Reconsider the starting mesh when consecutive corrections move the defect elsewhere. If overlapping parts repeatedly expose each other, compare a continuous replacement for the affected region while preserving the rest of the sculpt. Keep a side-by-side baseline if starting fresh.

### Character review deliverables

For a batch, compare each figure with its own baseline. After a deformation check for flipped or collapsed faces, changed normals and movement outside the selected region. Keep the best visually sound revision per figure. Identify which received local fixes, broader revisions or no change. Label the sculpt and the mesh and clip used in any motion preview separately when their revisions differ.

For a stylized face, trace the few plane changes still visible at portrait size. Mark where the longest cheek or jaw edge begins and ends. Let secondary edges taper before they cut a groove beside the mouth. Check the lit three-quarter view and both profiles against the character's drawing.

Lead each review with an uncropped crown-to-sole front comparison. Put the character's turnaround on the left, the immediately preceding checkpoint in the middle and the saved revision on the right. Match scale, camera, exposure and ground line across the sculpt renders. Leave a small margin above the hair and below the shoes.

Follow with matched front, three-quarter and profile portraits. Include the opposite side when it reveals a different attachment or silhouette. For each owner-reported defect, include a readable crop from the reported angle and a corresponding clay or unlit check where it distinguishes a shape defect from a paint defect. Include a three-quarter and back view of the full figure for the outfit review. Link the editable Blender file. Record the exact checkpoint, the visual result and the remaining discrepancy alongside its boards.

Use the [sculpt diagnostics](references/sculpt-diagnostics.md) to choose a test for the observed symptom. [Bram’s smile study](../../examples/bram/smile-clay.jpg) shows the same expression in front, three-quarter and profile clay views.

When painted facial detail makes a sculpt look strange, compare the neutral-clay head and a height-aligned silhouette with the drawing before judging shape. Use the [character surface material workflow](../character-surface-materials/SKILL.md) for UV authoring, texture repairs and paired unlit and relit checks. Record geometry and surface judgments separately if their quality differs.

## Review wearable equipment on the roster

Anchor asymmetric details to the wearer's side and name the view that resolves any disagreement between drawings. Check the rim, opening, hose endpoints and paired parts in a real rotation. An illustration of a worn item establishes its intended appearance. Mount the actual model on the actual dressed sculpt to judge clearance. Use the roster's size extremes and keep the same rigid hardware dimensions where the design calls for a common module. Fit the straps and attachment positions around clothing. Inspect the places where flexible parts meet rigid ones, then check head turns and moving joints on the animated rig when available. Record which bodies and poses were actually tested.

For closed gloves or footwear, inspect the silhouette with the underlying hands or shoes visible first. Follow a fingertip or toe to its endpoint on the mounted mesh. A wrist socket can look aligned while the two sets of fingers diverge below it. If a closed glove replaces the hand, retain the fitted glove, the exact sculpt revision, and a reproducible visibility mask. Inspect neighboring clothing with the mask applied. Connected hand geometry below the cuff makes a safer selection than a box around a hanging hand beside a trouser pocket.

When assembling a fit scene from an existing Blender file, list the dressed meshes in its active view layer first. Appending every datablock with a matching name can also bring in orphaned or superseded parts. Use the verified scene membership for the comparison and any visibility mask.

## Plan the runtime derivative

For game-bound models, establish the intended on-screen size, closest inspection view and simultaneous character count before adding detail. Record the selected figure's evaluated triangles, material regions and image usage; exclude reference meshes, hidden studies and the render stage. Keep the editable sculpt as the visual source. Use a separate derivative to test material consolidation, export topology and LODs without disturbing accepted features. Do not treat a low triangle count as proof of low runtime cost.

For an animated character, reproduce an in-game pose that strains the edited area. Record the clip, frame and camera alongside the rest pose. Use the [runtime delivery checks](references/runtime-delivery.md) to trace a deformation through the exported mesh and review performance at handoff.

## Close a checkpoint

Save and reopen the editable file, confirm the intended scene and packed references, and inspect its opening view. Frame the whole figure when delivering body work. Update the current comparison and model link together. Keep temporary diagnostic images in item scratch. If claiming success for protected geometry, compare the corresponding mesh and transform data. Scope manifold, face-area and pose checks to the surfaces actually tested.

Record which visual changes were approved, the exact file, the comparison images and any remaining discrepancies. Track rigging, animation, export and in-game testing separately.

For a roster milestone, preserve the accepted first-pass file and its hash when it is the baseline for the next target. Match every final file to its own color and clay captures. Reopen it and verify the exact turnaround bytes inside the scene. Record per-character residuals alongside the visual estimate.
