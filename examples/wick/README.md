# Wick, travelling lamp tender

![Full-figure comparison of the design, first sculpt and revised sculpt](review.jpg)

Wick is an original mechanical character for use outside any particular game. The brim protects the lantern housing, the two amber lenses carry the expression, and a canvas kerchief and mailbag give the figure a trade. The illustrated turnaround was generated for this study. The meshes, painted material swatches, skeleton and animation were authored for Wick.

## Animation

![Wick notices the viewer, waves twice and nods](greeting.gif)

[Watch the four-second greeting in MP4](greeting.mp4). The preview was rendered from the reimported [GLB](wick.glb). The [editable Blender scene](wick.blend) opens with the greeting selected. Press Space to watch it or switch actions in the Action Editor.

| Action | Blender frames at 24 fps | Motion |
| --- | --- | --- |
| Lamptender greeting | 1–97 | Wick looks up, raises the hand, waves twice, nods and settles. |
| Lantern idle | 1–73 | A gentle turn of the head and forearms. |

## Sculpt review

The [turnaround](turnaround.png) governs the front, side and back. The first pass established the bell brim, lantern face and flared coat. Its shoulder bearings poked through the poncho, and the cloth obscured the kerchief's lower edge. The revision tucks the bearings under the cloth, makes the kerchief continuous, and carries the sling from the shoulder to the side of the satchel. The flap has a stitched edge and a separate clasp. Reducing the mottling on the fabric keeps the wear strongest on the patinated metal.

![Three-quarter, profile, rear and neutral-clay views of the revision](views.jpg)

The brim and luminous eyes hold their outline when the head turns. The scarf and poncho still have softer folds than the illustration, and the steel pivots give the hands a stiffer pose. The poncho's left side lifts with the waving arm. The shoulder strap and bag stay with the torso.

![Design and modeled face from the front, three-quarter and side](portrait.jpg)

## Export check

The GLB contains 27,758 triangles in 12 material sections. It was reopened in Blender 5.2 and rendered with the source camera and lights. The original idle review recorded matching front silhouette masks and a mean figure-color difference of 0.29 on a 0–255 scale. Sampled vertices moved up to 2.9 cm during the idle and returned to their initial positions at the loop boundary. The greeting raises the wrist 64 cm and returns every joint to its starting transform. Both feet stay planted. The exported idle matches the previous export at all 73 sampled frames. Verification covered Blender and the GLB round trip. Engine import and target-hardware performance remain untested. [Export record and file hashes](export.json)
