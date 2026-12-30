---
name: 3d-model-authoring
description: Build or reshape an editable 3D asset. Use for sculpting characters, modeling props and architectural parts, fitting assemblies or preparing geometry for motion.
---

# 3D model authoring

Start from the selected reference and the latest approved editable source. For a revision, name the visible change and the features to preserve. Keep an untouched comparison until the revision passes review.

For a new full-body character, establish the [construction views](../game-art-reference-selection/SKILL.md#check-the-turnaround) and [seven-view turnaround](../character-sculpt-review/references/seven-views.md) before modeling. Reuse the selected sheet when it already exists. Otherwise, prepare it from the chosen references at one consistent level of detail. If the user requested design approval first, present the sheet and wait for that approval before sculpting. For revisions, keep the approved sheet as the comparison baseline.

Before using a new or revised character sheet, [review the hands and feet](../game-art-reference-selection/SKILL.md#review-hands-and-feet) in each affected view.

## Build the form

- Establish scale, axes and the support or attachment point. Use the view that resolves each dimension. A front drawing can fix width while leaving depth uncertain.
- Block out the main masses together. Compare the silhouette, negative space and overlaps from the intended view and a view that exposes depth before adding detail.
- On a full figure, run the [seven-view silhouette overlays](../character-sculpt-review/references/seven-views.md) at blockout and after each shape pass. Correct major masses and gaps before detailing. Use the per-view targets and three-pass stopping rule there to decide when to move on.
- Before sculpting features, compare each identity-defining mass in isolation and on the assembled blockout. Align the drawing and model at two landmarks using uniform scale. Compare widths at several heights, the widest point, the peak and where the outline changes direction. For character head and hair fitting, eye spacing and hand construction, follow [original game character](../original-game-character/SKILL.md).
- For paired openings, measure center spacing, width and height independently against stable landmarks. When moving a rim, check the fit of anything seated inside it. Preserve intentional asymmetry and check for stretching from an oblique view.
- Where two rims meet, shape their taper into the surrounding surface and distribute the narrow edge loops along the opening.
- For a faceted surface, set the major plane breaks at the intended viewing size. Blend corner normals within each plane and keep the defining edges distinct.
- Fit parts on their actual supports. Set pivots at the joints and allow clearance through the intended range of motion. Preserve existing sockets, rig bindings and material assignments where they still apply.
- Model details that change the outline, open a gap or cast a distinct shadow. For shallow relief and paint, use [character surface materials](../character-surface-materials/SKILL.md) when working in Blender.

## Author a character gesture

For character gestures, rig-driven reaches, planted props and wide limb turns, follow [original game character](../original-game-character/SKILL.md#author-the-motion-and-export). Vary the leading side, preparation, accent, hold and recovery to suit the action, and plan clearance for the face, clothing and attachments. Review the moving silhouette and the [transition into the next pose](../3d-model-review/SKILL.md#check-the-fit-in-motion).

## Review the saved asset

Reopen the candidate, verify its dependencies and use [3D model review](../3d-model-review/SKILL.md) against the reference and any prior version. Correct visible discrepancies and repeat the affected views before presenting it. When placing the asset in an environment, continue with [3D scene authoring](../3d-scene-authoring/SKILL.md).

For a batch, record the intended change and protected regions per asset. Apply shared procedures to each asset's landmarks. Use the [batch revision checks](../3d-model-review/SKILL.md#review-a-local-or-batch-revision) for each saved asset. State which assets received a local adjustment, a broader revision or no change.
