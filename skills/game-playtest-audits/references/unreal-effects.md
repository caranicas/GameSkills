# Review Unreal effects in Play

Use the [Effects Room guide](../../../unreal/README.md#standalone-effects-room) for the IdeaLab entry point and controls. Choose the accepted clip or asset using the [effects references](../../game-art-reference-selection/SKILL.md#effects-references). For example, compare lava mass, contact and recovery with the approved [flow and quench clip](../../../unreal/lava-flow.mp4).

## Review in Play

Keep camera, lighting and exposure matched for the first comparison. Add an oblique view when depth hides contact or separation. For interacting effects, record approach or onset, steady contact, separation, and restart. Re-enter the view from a distant camera as well as from a fresh launch. If a manually controlled Niagara source fails on return, check emitter bounds, activation state and which camera scalability evaluated during the cut.

When several studies share a room, switch through their normal camera controls. Exercise a reused key in each relevant view, then return to verify which settings persisted and which particles, lights or input modes reset. For example, pause the rain, switch to winter weather and press **P** again. Confirm only spindrift changes there and the rain resumes when you return. Turn refill off before comparing the same snow tracks across two cameras so weather can keep running without changing the tracks.

Replay the same trigger from reset, then change one layer or parameter. Name the symptom, the control, the predicted correction and the next comparison if it fails. For example, replay a flyover with the original wake foam lifetime, then increase only the lifetime. The readable trail should extend farther aft. If the trail still vanishes only at altitude, test its width at the same height. For a subtle optical feature, compare the same paused frame with the feature enabled and disabled.

Record the benchmark's approval status and the candidate revision. Attach matched stills for shape and placement or a motion clip for timing and propagation. Name the cue each capture establishes. A still of the boat at the dock can show foam color. The flyover clip shows whether the wake lasts through the shot.

For a cost claim, warm shaders first and alternate on/off windows with matched camera, resolution, quality tier and inputs. Measure on the target tier and report hardware, the sampled range and normal variation. If the layer is too costly, try a cheaper version of its visible cue, such as a tapered foam strip in place of dense spray for a high camera. Replay against the same visual benchmark to check what the alternative preserves. Use the [performance comparison](performance-comparison.md) for measured before-and-after claims.

## Find what owns the defect

Freeze a frame to check shape and shading, then replay the transition. A straight cut across a glowing stream usually belongs to the mesh outline. A highlight that ignores a moving light belongs to the material. A convincing puff following a rigid diagonal path belongs to particle motion. A plume that persists at the old contact point belongs to interaction state. Change the layer responsible and repeat the same shot.

- If a launch disappears on the first capture, let materials finish compiling and replay from a fresh start before judging brightness.
- If a spreading fire front advances in a straight line, inspect ignition arrival times across the surface. Follow the front around a gap and confirm an isolated patch stays unlit. Shut the source off and watch existing smoke finish.
- Inspect both launches of a replayable burst at playback speed. Use the [replayable firework checks](replayable-fireworks.md) for paused layer comparisons, backward and forward seeks, and cleanup. For a beam, compare a bright frame, a dark frame and smoke beyond its endpoints.

## Check combined outcomes

- Compare the [resolved outcomes](gameplay-outcomes.md#start-with-the-rule) with what appears at each contact. Aim past a bystander and check that only the intended target reacts. For a group shield with a speed boost on successful escape, include a trapped ally and a free ally. Both get the shield. Only the ally who escapes gets the boost.
- At the player camera, hide travel and ambient particles. Can you tell which result reached the character from the motion on the body alone? If the chest hit drifts toward the waist in a crouch, compare its anchor with the posed torso. If a surface disappears entirely, check material compilation and the active mesh slots in Play.
- Restore the other layers. Stagger the two responses and watch the shorter one end while the other continues. Repeat from the opposite side when supported. For video review, put matched examples in one edit at normal speed and replay a brief overlap slowly if needed.

## Sweep the roster and poses

- For anything held or worn on a hand or foot, look at each character from the front in the resting pose and in one raised-arm pose. A stone glove that floats beside Tansy's hip while it fits Bram usually means the effect follows the shared wrist joint. Compare that joint with the middle of the modeled hand on every character, since the gap differs with each sculpt. A character holding a cane or tool needs its own look, because the prop can pull the measured middle away from the hand.

- Trigger the effect through its normal route on every roster entry in each supported fitting pose. Record the model revision, variant, pose and result for each pair. At the player camera, check ground contact, facing, body coverage and crown clearance wherever the effect uses them. Check the entire intended surface, including separate parts and material slots. Add a side or oblique view if a gap is hidden.
- Capture matched playback before and after a fit change. Keep the character, pose sequence, camera, lighting, exposure and trigger timing fixed. Include onset, movement through a bend or turn, return to the starting pose, and a second trigger. Watch for seams or patterns sliding over the skin. Record when fit is measured through a relevant change and an unchanged repeat to catch stale fits and redundant measurements.
- Switch characters while the effect is active, then switch back. Check the selected variant and look for leftover particles, stale mesh bindings or material overrides on the previous character. After reimport, confirm that Play uses the new mesh revision. Repeat the affected roster-by-pose pairs and playback, including any other entries using the changed mesh or binding.

For example, replay a protective aura from a planted stance through a crouch and back after reimporting a helmet. Check that the ring still meets the floor, the shell clears the revised helmet, and the ripple follows the jacket and gloves through the full motion. A clip captured before the reimport cannot establish the revised clearance.

## Water and contact

For feedback such as “the water looks wrong,” “the puddle barely ripples” or “the wake disappears from above,” use [water diagnosis](water-diagnosis.md) to isolate the visible layer in Play.

- Frame near reflections, the moving silhouette and the distant horizon together. If foam blankets distant water, check the crest mask for gamma conversion. For debris, hold the camera through a trough and the next crest to see the ends rise at different times.
- At waterfall shutoff, check that the last parcels land, the sheet clears and waves can still tilt floating objects away from the impact. Restart the source and repeat. If the sheet looks beaded, check how dense parcels are grouped into a continuous surface.
- Compare freshly quenched lava and hot lava at the same flow time. The contact region should change while upstream channels match. Divert the waterfall and check that spray moves to the new landing point while existing steam drifts from the old one.
- Orbit spray at a frozen frame with the rainbow contribution enabled and disabled. Check that the color stays within visible spray and disappears at other angles.

## Snow and winter weather

Use the [snow review](snow-and-winter-weather.md) for persistent tracks, branch shedding, ground spindrift, and light changes across connected views.
