# Review Unreal effects in Play

Use the [Effects Room guide](../../../unreal/README.md#standalone-effects-room) for the IdeaLab entry point and controls. Choose the accepted clip or asset using the [effects references](../../game-art-reference-selection/SKILL.md#effects-references). For example, compare lava mass, contact and recovery with the approved [flow and quench clip](../../../unreal/lava-flow.mp4).

## Review in Play

Keep camera, lighting and exposure matched for the first comparison. Add an oblique view when depth hides contact or separation. For interacting effects, record approach or onset, steady contact, separation, and restart. Re-enter the view from a distant camera as well as from a fresh launch. If a manually controlled Niagara source fails on return, check emitter bounds, activation state and which camera scalability evaluated during the cut.

For a subtle optical feature, compare the same paused frame with the feature enabled and disabled. For a cost claim, warm shaders first and alternate on/off windows at the same resolution, camera and emitter load. Report the GPU, sample range and whether the difference exceeds normal frame-time variation. Use an in-engine motion clip for timing or propagation that a still cannot show.

## Find what owns the defect

Freeze a frame to check shape and shading, then replay the transition. A straight cut across a glowing stream usually belongs to the mesh outline. A highlight that ignores a moving light belongs to the material. A convincing puff following a rigid diagonal path belongs to particle motion. A plume that persists at the old contact point belongs to interaction state. Change the layer responsible and repeat the same shot.

- If a launch disappears on the first capture, let materials finish compiling and replay from a fresh start before judging brightness.
- If a spreading fire front advances in a straight line, inspect ignition arrival times across the surface. Follow the front around a gap and confirm an isolated patch stays unlit. Shut the source off and watch existing smoke finish.
- Inspect both launches of a replayable burst at playback speed. For a beam, compare a bright frame, a dark frame and smoke beyond its endpoints.

## Water and contact

- Frame near reflections, the moving silhouette and the distant horizon together. If foam blankets distant water, check the crest mask for gamma conversion. For debris, hold the camera through a trough and the next crest to see the ends rise at different times.
- At waterfall shutoff, check that the last parcels land, the sheet clears and waves can still tilt floating objects away from the impact. Restart the source and repeat. If the sheet looks beaded, check how dense parcels are grouped into a continuous surface.
- Compare freshly quenched lava and hot lava at the same flow time. The contact region should change while upstream channels match. Divert the waterfall and check that spray moves to the new landing point while existing steam drifts from the old one.
- Orbit spray at a frozen frame with the rainbow contribution enabled and disabled. Check that the color stays within visible spray and disappears at other angles.
