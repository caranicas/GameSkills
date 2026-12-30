---
name: unreal-game-effects
description: Build real-time Unreal effects using Niagara, materials, procedural meshes, and simulated surfaces. Use for emitters, beams, character effect fitting, water art direction and troubleshooting, molten flow, deformable snow and winter weather, and interactions between effects.
---

# Unreal game effects

Choose a visible event to judge at the player camera. For example, when a fire goes out, the flame collapses, the light fades, and the last smoke continues upward. Preview the event against a simple background with enough contrast to see both bright edges and thin translucent regions.

For water art direction, start with [choose the water look](references/water-and-contact.md#choose-the-water-look). The same reference covers displaced oceans, falling sheets, floating objects, [interactive rain puddles](references/water-and-contact.md#interactive-rain-puddles), molten crust, steam and spray optics. For a visible problem with existing water, use [water diagnosis](../game-playtest-audits/references/water-diagnosis.md).

## Build a first pass the user can tune

1. Restate what the user sees and what should read at the intended camera. Pick a visual benchmark with them when available. Record the source or revision, the specific cue it demonstrates, and whether it is exploratory or approved. See [effects references](../game-art-reference-selection/SKILL.md#effects-references).
2. Build the largest readable shape and the main motion first. Add contact, shading and accents where the shot needs them. Explain each relevant term through a control and its on-screen result. For a boat, displacement raises the surface under the hull, and foam gives the wake a white trail the player can follow from above. Give the user a short request they can reuse in those terms.
3. Expose independent preview toggles or sliders for the layers the user needs to compare. Use the existing preview controls when possible. Save a baseline preset and provide a repeatable trigger and reset with the same starting state, inputs and camera. For example, replay one boat pass and toggle wake foam while the swell and boat motion continue.

## Fire, smoke and beams

- **Spreading surface fire.** Vary travel time smoothly across connected patches and give each patch its own burnout time. Drive the surface glow and flame births from those same times.
- **Carry a flame look to a moving source.** Sample the reference emitter at its base, edge and lifted tips. Drive its heat colors and scrolling noise with each new particle’s phase. Anchor the bright base to the active patch and let short-lived tips detach and cool. Release smoke at the patch’s position during its burn, then advance each puff from its stored birth position. Record through burnout so the rise, expansion and fade remain visible.
- **Replayable bursts.** Frame the launch trail, peak bloom and last falling embers in one shot. Set up a second trigger to light the earlier smoke. Use the [replayable firework construction guide](references/replayable-fireworks.md) for shell shapes, timed layers and comparison controls.
- **Flame and smoke.** Give the flame a compact, bright base and a faster-breaking tip. Give the smoke its own emitter, rise speed, lifetime and opacity envelope. Fade the nearby light independently of those remaining particles.
- **Beam.** Give the beam geometry an explicit length, orientation and bounds. Drive the emissive pulse and its contribution in crossing smoke from the same pulse value.
- **Editable assets.** Keep authored materials and emitter settings accessible in the Content Browser. When explaining provenance, distinguish an engine emitter template or primitive from the motion, materials and interaction logic authored for the effect.

## Compose character effects by outcome

Map each resolved change to its recipient and contact time. Let the ability define the launch and path. Reuse the same response whenever a character receives the same outcome. For a preview, specify which conditions succeeded and which recipients were skipped.

Give each response a recognizable origin, direction and finish. For example, let a shield close inward around the torso while a speed boost sweeps up from the boots. Fit a chest impact to the posed torso or a chest socket. Add fine highlights along the moving edge once the larger motion reads at the player camera.

If several responses share a mesh overlay, give each its own start time and mask on that recipient. Clear each channel when it finishes and restore the original material when the last one ends. Check [combined outcomes in Play](../game-playtest-audits/references/unreal-effects.md#check-combined-outcomes).

## Materials that measure their own object

Some materials read a pixel's height or position on its object, for example to darken the foot of a wall or stop paint at a set line.

- Give each optional band its own on/off test, such as `Height > 0 && z < Height`. Keep the "off" value out of the comparison itself.
- Blend across a small width wherever a position decides between two looks. Flat sheets and the undersides of blocks lie exactly at height zero, and rounding there changes from frame to frame.
- Preview the material on a thin sheet, on the underside of a block and on a tall wall before using it across a level.

For example, a plaster material with an optional damp line at the floor should look the same on Bram's ceiling whether the line is set to zero or left out. Then [hold the view still](../3d-scene-review/SKILL.md#hold-the-view-still) in the running game.

## Fit effects to a character roster

Use this workflow when adding a shared character effect or updating the models it uses.

1. Select the effect, its variant and eligible mesh components from character or loadout data. Keep shared defaults and explicit overrides in that data so the same binding path handles each roster entry.
2. Measure the assembled character once its intended pose is applied. Use foot contact for the ground plane, the character's intended forward axis for facing, the posed silhouette for body extent, and the top of the visible head or headgear for crown clearance. Use each anchor only where the effect needs it. For something held or worn on a hand or foot, measure the middle of the modeled hand or foot from its skinned vertices, leaving out held props, and save it as a socket when the model is imported. A shared skeleton can place the wrist joint well outside a character sculpted with closer arms. Cache the fit and measure again only when a mesh, attachment, scale, or pose change affects those anchors. Invalidate affected fits after reimport even when the asset reference stays the same. Let attachments and skinning carry the effect through ordinary movement.
3. For a surface effect, include every intended visible mesh part and material slot, such as clothing and accessories. Build the pattern in a common character rest space, then carry its coordinates with the deformed surface so the pattern stays attached as the parts move.
4. On rebind, release the previous mesh bindings, restore overridden materials, and stop or detach old emitters before applying the new selection. Use the same cleanup when clearing the effect.

For example, a protective aura can place a ring at the planted feet and size a shell to the posed body and helmet. A ripple across the jacket and gloves can share a rest-space origin so both parts follow the wearer's motion as the arms bend.

## Snow and winter weather

Use [snowfield and winter weather](references/snow-and-winter-weather.md) when snow must hold a track, collect on objects, or respond to wind and changing light.

## Review the saved effect

Use the [Unreal effects review](../game-playtest-audits/references/unreal-effects.md) in Play, including the roster sweep for character effects. Correct supported findings and repeat the affected transitions before handoff.
