# Water and contact studies

## Ocean

Check vertex spacing against the shortest swell the mesh must carry. Concentrate vertices near the observer and move fine wind ripples into the shading normals. Give the water a darker body and let the scene lights produce the moving specular highlights. Attenuate fine ripples as their projected wavelengths approach a pixel. Review near reflections, the moving silhouette and the distant horizon in the same shot.

For storm whitecaps, use crest height and slope to place a broken foam lip and a thinner trail down the shoulder. Keep crest masks linear when uploading vertex colors. If foam blankets the distant water, check for gamma conversion before changing the crest threshold.

For wave-tossed debris, sample the rendered wave field at points spread along the length and width of each rigid body. Apply buoyancy at each submerged point and compute drag from the difference between the local water velocity and the body’s velocity at that point. Review from a fixed camera through a trough and the following crest so you can see one end rise before the other.

## Waterfall and floating objects

A display waterfall can use a curved sheet with a visible lip, accelerating streaks, thinning edges and separate impact spray. When the brief calls for a pool that responds, carry impacts into a simulated surface. A local fixed-step shallow-water grid can propagate ripples to floating objects. Sample height and slope across each object's footprint for bob and tilt.

If the stream looks like beads, keep the falling parcels for dynamics and reconstruct a continuous sheet through dense groups. Draw separated parcels as droplets. Spread each impact over neighboring cells with a balanced displacement so the grid produces traveling rings. At shutoff, check that the last parcels land, the sheet clears, and a wave can still tilt a leaf farther from the landing point. Then restart the source.

## Lava and quenching

Start with a low, rounded tongue that meets the ground. Build an uneven footprint, raised folds and thicker shoulders into the mesh so the mass reads with emission turned down. In the lit material, concentrate emission in exposed channels between darker crust. Advect the hotter center faster than the banks. Judge the crust under the scene key and tune the warm spill on the ground separately.

Use the flow footprint and surface height to locate the waterfall impact. Drive a local cooling mask and steam emission from that contact. Let the cooling mask build during contact and decay as fresh lava passes after separation. Check two frames at the same flow time, one freshly quenched and one hot. The impact area should change while upstream channels match.

## Steam and spray

Give contact steam an upward launch, curl and a crosswind that bends it as it rises. Vary translucency enough to see the hot seam through gaps. Divert the waterfall. The remaining steam should drift from the old contact while spray follows the new landing point. A nearby smoke source makes speed, density and dissipation easier to compare.

For a primary rainbow, tint the spray droplets according to the camera ray's angle from the direction the sunlight travels. A narrow response near 40–42 degrees can suggest the bow without tracing light through individual droplets. Orbit the view and compare a frozen on/off pair. The color should stay inside visible spray and disappear at other angles.
