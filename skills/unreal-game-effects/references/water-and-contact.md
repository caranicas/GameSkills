# Water and contact studies

## Choose the water look

Start with what the user sees, the view where it matters, and what they want to see instead. For “my water doesn't look right,” ask for a still or short clip if it would help, or invite a description such as “it looks like glass from above” or “I lose the boat trail when I fly past.” Use the scene or reference already supplied. If the target style is open, offer two directions in visible terms, such as a clear bay with a readable bottom or a graphic sea with broad blue shapes and white crest marks.

Choose the strongest cue for that look first. For realistic water, show a believable change with depth and viewing angle, then add the motion and contact cues the scene needs. For stylized water, pick a palette, a few large shapes and a signature mark such as ink bands or a glow. Start with the shared surface material and motion controls. Save the chosen values as a material instance and matching effect settings where applicable. Keep the baseline and named presets in the same controls so the next body of water can start with an existing look and tune it for its own camera.

| Starting preset | First choices at the player camera |
| --- | --- |
| Clear bay | Let the shallows show through with gentle refraction. Let the bottom fade into a deeper color as the path through water grows. Keep stronger sky reflections at grazing angles and leave room for an occasional sun glint. |
| Cel-shaded sea | Use a few blue value bands and broad, broken cream-white shapes at crests and contacts. Reduce fine normal detail and mirror reflections so the large shapes read. |
| Inked waves | Use sparse lines that follow wave height, with thicker accents on a few crests. Soften glints and keep the palette limited so the ink stays legible. |
| Glowing lagoon | Leave broad dark water between bright turquoise accents. Drive the glow from moving crests or recent disturbances and keep ordinary glints subdued. For a geometric neon look, use a more even surface pattern. |
| Cracked ice | Keep the surface still, with pale plates and darker cracks at a scale the camera can resolve. Use frost patches and deliberate reflections to cue a solid sheet. |
| Molten flow | Use dark crust around bright channels, with slow movement and a thicker shoulder where the flow meets solid ground. See [lava and quenching](#lava-and-quenching). |

### Name the controls by what they change

Teach only the terms that help with the current shot. Use the project's control names when known and describe the visible result when a control has to be added.

- **Transmission and absorption.** Transmission lets the submerged scene show through. Absorption removes light along its path through the water, often with a color shift. Raise transmission to reveal shallow stones. Increase absorption to make deeper stones fade sooner while keeping the shallows legible.
- **Refraction, reflections, Fresnel and highlights.** Refraction bends the view of what lies beneath, so a submerged tile edge can look offset through a ripple. Reflections show the sky or surroundings above the surface. Fresnel describes the increasing reflection at a shallow viewing angle. Highlights are bright specular glints from lights. Reduce glint intensity or soften the glint with roughness if it steals attention from the boat.
- **Bottom caustics and surface patterns.** Bottom caustics are streaks of focused transmitted light on a submerged surface. A shader control called *surface caustics* may reuse a similar pattern on the water itself for drawn foam, cracks or neon cells. Increase pattern scale to make larger cells and use jitter to vary their spacing and shape. Low jitter helps a regular grid read.
- **Displacement and normals.** Displacement moves the surface geometry and can raise the silhouette. Normals change how small ripples catch light on the same geometry. Use displacement for the swell that lifts a boat and normals for smaller ripples within it.
- **Contours, emission and pixel size.** Contours draw bands at selected wave heights. Increase their spacing to get fewer bands. Emission makes selected areas appear self-lit. Bloom controls the halo around those areas and scene lighting governs whether nearby objects pick up light. Pixel size sets the visible block size in a pixelated treatment. Judge it at the target resolution.
- **Foam and wake.** Foam marks breaking water or contacts. A wake is the trailing disturbance from a moving object and can carry both waves and foam. Give its foam width, breakup and fade controls so a white trail can read at a distance and dissolve behind the boat.
- **Ambient drift, interactive waves and damping.** Ambient drift moves wind patterns or the base swell. Interactive waves start at a boat, drop or impact and have their own propagation speed. Damping sets how quickly those waves lose amplitude. Let a splash travel farther by lowering damping while keeping a calm background drift.

Give the user wording they can reuse. For example, “When the camera flies over the boat, keep the sea a calm blue and give the boat a broad white wake I can follow through the pass. Break up the tail as it fades. Keep the small ripples subdued at that height.” Check a single change and its expected outcome using [water diagnosis](../../game-playtest-audits/references/water-diagnosis.md).

Explore the [Wobble FX stylized water demo](https://dxu.github.io/wobble-fx/stylized-water/) by switching between its realistic and graphic looks overhead, then toggling one layer. The [source and control notes](https://github.com/dxu/wobble-fx/tree/main/stylized-water) show how a shared surface and wave simulation can support multiple looks. The recipes above use portable controls whose names and ranges can vary by renderer.

## Ocean

Check vertex spacing against the shortest swell the mesh must carry. Concentrate vertices near the observer and move fine wind ripples into the shading normals. Give the water a darker body and let the scene lights produce the moving specular highlights. Attenuate fine ripples as their projected wavelengths approach a pixel.

For storm whitecaps, use crest height and slope to place a broken foam lip and a thinner trail down the shoulder. Keep crest masks linear when uploading vertex colors.

For wave-tossed debris, sample the rendered wave field at points spread along the length and width of each rigid body. Apply buoyancy at each submerged point and compute drag from the difference between the local water velocity and the body’s velocity at that point.

## Waterfall and floating objects

A display waterfall can use a curved sheet with a visible lip, accelerating streaks, thinning edges and separate impact spray. When the brief calls for a pool that responds, carry impacts into a simulated surface. A local fixed-step shallow-water grid can propagate ripples to floating objects. Sample height and slope across each object's footprint for bob and tilt.

Use falling parcels for dynamics and reconstruct a continuous sheet through dense groups. Draw separated parcels as droplets. Spread each impact over neighboring cells with a balanced displacement so the grid produces traveling rings.

## Interactive rain puddles

Build a shallow water surface and a wider damp border from the same irregular footprint. Give the water a readable reflection and place it over floor detail that can reveal refraction. Sample each drop's landing point once and use it for the streak, the surface impulse and any splash. Let rain, footsteps and other contacts call one water entry point with a world position, strength and radius. Check the footprint there so a hit on dry floor never starts a water ring.

Keep recent contacts on the surface. Expand and damp a radial wave from each hit, then combine their slopes in the material normals. Use those normals for the highlights and screen-space refraction. Give rain births, the motion clock and refraction their own preview controls. In [IdeaLab view 8](../../../unreal/README.md#standalone-effects-room), stop the rain and let its last rings fade before triggering a single footstep. Freeze the result and toggle refraction while the reflections stay visible.

## Lava and quenching

Start with a low, rounded tongue that meets the ground. Build an uneven footprint, raised folds and thicker shoulders into the mesh so the mass reads with emission turned down. In the lit material, concentrate emission in exposed channels between darker crust. Advect the hotter center faster than the banks. Judge the crust under the scene key and tune the warm spill on the ground separately.

Use the flow footprint and surface height to locate the waterfall impact. Drive a local cooling mask and steam emission from that contact. Let the cooling mask build during contact and decay as fresh lava passes after separation.

## Steam and spray

Give contact steam an upward launch, curl and a crosswind that bends it as it rises. Vary translucency enough to see the hot seam through gaps. Store the steam birth position and drive new spray from the active landing point.

For a primary rainbow, tint the spray droplets according to the camera ray's angle from the direction the sunlight travels. A narrow response near 40–42 degrees can suggest the bow without tracing light through individual droplets.
