---
name: 3d-scene-review
description: Evaluate a composed 3D scene against its intended views. Use for camera framing, scale, visual hierarchy, lighting, shadows, occlusion and transitions.
---

# 3D scene review

Start from the saved scene in its intended camera and display settings. Compare it with the design and any accepted baseline at the same framing and output size. For review-only requests, report findings without editing.

- **Composition.** Identify what draws the eye first. Compare the subject's size, surrounding space and contrast with the design. Use a familiar object to check relative scale.
- **Lighting.** Trace unexpected shadows or light leaks back toward the source, including off-camera geometry. Isolate the light or suspected obstruction at fixed exposure. Verify that intended shadows survive the correction.
- **Visibility.** Check the populated view, camera extremes and relevant transitions. Look for clipping, floating objects and anything obscuring the focal subject or an action.
- **Continuity.** For two cameras in one room, use fixed landmarks to check prop location, scale, and attachment points. Verify that surface contact and shadows agree when the player changes views. Check intended occlusion at the player camera, such as a lantern or crate partly framed by a doorway or low wall.

If the issue follows one asset across views, isolate it with [3D model review](../3d-model-review/SKILL.md). For interaction and input behavior, use [Focused Game Playtest Audits](../game-playtest-audits/SKILL.md) when applicable.

For Niagara, real-time materials and simulated surfaces, use the [Unreal effects review](../game-playtest-audits/references/unreal-effects.md).

## Hold the view still

A single screenshot can hide flicker. Run the scene in the player's renderer with the camera at rest and save about eight frames in a row. Subtract the darkest value of each pixel from its brightest and view the result as a picture. Only things meant to move should show, such as a breathing character or a flame. Include a floor seen at a low angle, a ceiling or beam from below, and any flat sheet such as a sign, card or painted mark.

When a resting surface lights up in that picture, use the pattern to find the cause:

- **Whole surface switches between two looks.** A material is comparing a position with a value the surface sits exactly on. Look for a height, edge or side test with no blend and no off switch.
- **Torn or striped patches that change with the camera.** Two surfaces share the same place. Hide one. If the tearing stops, separate them or remove the covered part.
- **Shimmer only along shadows or thin edges.** Turn off that shadow or the temporal smoothing in turn and see which one the movement follows.

Change one thing at a time and repeat the same frames. Swapping the mesh can stop the flicker while the faulty material stays in use elsewhere, so put the original mesh back once and confirm that the correction holds there too.

## Modular layout and overlay checks

- Reopen two populated modular layouts. Check connector alignment at landings and verify key paths and spans from each authored camera. A roof fixture or overhang can obscure a joined span even when the walkable surface is clear.
- Check clearance along both edges and the center of each walkable surface. A visible stair or ramp can still intersect an adjacent wall. For continuous terrain, temporarily hide structures and overlays to inspect joins between destinations.
- At fixed exposure, compare a thin support, internal ledge and outer silhouette. Check visible surfaces, edge lighting and whether bright outlines compete with the playable path. Reject the preview if an assembled mesh blocks a required sightline.
- For scenes with a projected or surface grid overlay, compare it at the ground cut, across vertical faces and on upper ledges. Judge line coverage and brightness separately on a flat wall and a corner at display size.
- If a continuous ledge highlight breaks into dots, inspect overlapping strip ends and separate corner light sources. Recheck close up and at overview scale after correcting the overlap.

Show the affected view and explain the visible consequence. For a fix, repeat that view and an adjacent state that could regress. Distinguish a source preview from a result verified in the running application.
