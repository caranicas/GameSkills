---
name: unreal-game-effects
description: Build real-time Unreal effects using Niagara, materials, procedural meshes, and simulated surfaces. Use for emitters, beams, water, molten flow, and interactions between effects.
---

# Unreal game effects

Choose a visible event to judge at the player camera. For example, when a fire goes out, the flame collapses, the light fades, and the last smoke continues upward. Preview the event against a simple background with enough contrast to see both bright edges and thin translucent regions.

For displaced oceans, falling sheets, floating objects, molten crust, steam and spray optics, follow the [water and contact studies](references/water-and-contact.md).

## Fire, smoke and beams

- **Spreading surface fire.** Vary travel time smoothly across connected patches and give each patch its own burnout time. Drive the surface glow and flame births from those same times.
- **Carry a flame look to a moving source.** Sample the reference emitter at its base, edge and lifted tips. Drive its heat colors and scrolling noise with each new particle’s phase. Anchor the bright base to the active patch and let short-lived tips detach and cool. Release smoke at the patch’s position during its burn, then advance each puff from its stored birth position. Record through burnout so the rise, expansion and fade remain visible.
- **Replayable bursts.** Frame the launch trail, peak bloom and last falling embers in one shot. Set up a second trigger after the first fades.
- **Flame and smoke.** Give the flame a compact, bright base and a faster-breaking tip. Give the smoke its own emitter, rise speed, lifetime and opacity envelope. Fade the nearby light independently of those remaining particles.
- **Beam.** Give the beam geometry an explicit length, orientation and bounds. Drive the emissive pulse and its contribution in crossing smoke from the same pulse value.
- **Editable assets.** Keep authored materials and emitter settings accessible in the Content Browser. When explaining provenance, distinguish an engine emitter template or primitive from the motion, materials and interaction logic authored for the effect.

## Review the saved effect

Use the [Unreal effects review](../game-playtest-audits/references/unreal-effects.md) in Play. Correct supported findings and repeat the affected transitions before handoff.
