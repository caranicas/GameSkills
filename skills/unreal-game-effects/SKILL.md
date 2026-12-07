---
name: unreal-game-effects
description: Build and review real-time Unreal effects using Niagara, materials, procedural meshes, and simulated surfaces. Use for emitters, beams, water, molten flow, and interactions between effects.
---

# Unreal game effects

Choose a visible event to judge at the player camera. For example, when a fire goes out, the flame collapses, the light fades, and the last smoke continues upward. Preview the event against a simple background with enough contrast to see both bright edges and thin translucent regions.

## Find what owns the defect

Freeze a frame to check shape and shading, then replay the transition. A straight cut across a glowing stream usually belongs to the mesh outline. A highlight that ignores a moving light belongs to the material. A convincing puff following a rigid diagonal path belongs to particle motion. A plume that persists at the old contact point belongs to interaction state. Change the layer responsible and repeat the same shot.

For displaced oceans, falling sheets, floating objects, molten crust, steam and spray optics, follow the [water and contact studies](references/water-and-contact.md).

## Fire, smoke and beams

- **Spreading surface fire.** If ignition advances in a straight line, inspect the arrival times across the surface. Vary travel time smoothly across connected patches and give each patch its own burnout time. Drive the surface glow and flame births from those same times. Replay a front splitting around a gap and check that an isolated patch stays unlit.
- **Carry a flame look to a moving source.** Sample the reference emitter at its base, edge and lifted tips. Drive its heat colors and scrolling noise with each new particle’s phase. Anchor the bright base to the active patch and let short-lived tips detach and cool. Release smoke at the patch’s position during its burn, then advance each puff from its stored birth position. Record through burnout so the rise, expansion and fade remain visible.
- **Replayable bursts.** Frame the launch trail, peak bloom and last falling embers in one shot. Trigger a second burst after the first fades and check both launches at playback speed. If a short event disappears on first capture, let the materials finish compiling and check a fresh replay before changing their brightness.
- **Flame and smoke.** Give the flame a compact, bright base and a faster-breaking tip. Give the smoke its own emitter, rise speed, lifetime and opacity envelope. Toggle the source off in Play and watch the existing smoke finish. Fade the nearby light independently of those remaining particles.
- **Beam.** Give the beam geometry an explicit length, orientation and bounds. Drive the emissive pulse and its contribution in crossing smoke from the same pulse value. Inspect a bright frame, a dark frame and smoke outside the beam footprint to catch disconnected flashes or light appearing beyond the endpoints.
- **Editable assets.** Keep authored materials and emitter settings accessible in the Content Browser. When explaining provenance, distinguish an engine emitter template or primitive from the motion, materials and interaction logic authored for the effect.

## Review in Play

Keep camera, lighting and exposure matched for the first comparison. Add an oblique view when depth hides contact or separation. For interacting effects, record approach or onset, steady contact, separation, and restart. Re-enter the view from a distant camera as well as from a fresh launch. If a manually controlled Niagara source fails on return, check emitter bounds, activation state and which camera scalability evaluated during the cut.

For a subtle optical feature, compare the same paused frame with the feature enabled and disabled. For a cost claim, warm shaders first and alternate on/off windows at the same resolution, camera and emitter load. Report the GPU, sample range and whether the difference exceeds normal frame-time variation. Use an in-engine motion clip for timing or propagation that a still cannot show.
