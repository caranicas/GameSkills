# Bram, pie baker

The [new static sculpt and paint study](oven-fresh/README.md) compares the illustrations with a fresh Blender model from eight angles. The walk below uses the earlier rigged model.

![Bram waddles with a cherry pie in both hands](waddle.gif)

Bram is a jolly village baker with a curled moustache, a flour-colored toque and a teal apron. He takes two short steps, rocking from clog to clog while keeping his cherry pie steady. [Watch the walk in MP4](waddle.mp4)

## Painted surfaces and hair

![The illustration, previous model and painted baker at full-figure and portrait scale](paint-review.jpg)

The [current Blender model](bram-painted.blend) uses brush marks sampled from the character art. The head has its own paint map so the cheek glaze, nose color and lip stay registered as Bram turns. The clothing and props share an atlas. Cream jacket cotton, worn teal canvas, red scarf, leather and seasoned metal each occupy their own region. The face and shared atlas have separate normal maps to catch light across the brush marks.

The temple hair sweeps over the ear into overlapping chestnut curls at the nape. Diagonal copper strokes from the illustrated moustache follow the modeled handlebar. The close-ups still show broader, more distinct locks than the art and less compression in the sleeves. [Matched profile and rear views, clay, unlit paint and alternate lighting](paint-details.jpg)

The walk preview at the top was rendered from the reimported GLB. The three color maps and two normal maps are embedded. Both hands meet the tin and the apron clears the trousers across all 49 sampled poses. [Export measurements and hashes](export.json)

## Earlier face and apron checkpoint

![The illustrated baker, the smile checkpoint and the refined model](refined-review.jpg)

The [face and apron checkpoint](bram-refined.blend) brings the apples of the cheeks up toward the lower lids. The lower lip projects in profile and rounds back into the chin. The apron sags in broad, uneven folds beneath the pie. Flour rubs follow the canvas, and browning varies across the lattice and crimped rim. [Clay profiles, cloth, pastry and rear views](refined-details.jpg)

## Earlier smile sculpt checkpoint

![Bram’s target, previous model and revised smile at full-figure and portrait scale](smile-review.jpg)

The [smile checkpoint](bram-smile.blend) opens on the face and contains the head reference. The first model had separate cheek and chin pieces and a flat mouth panel. This pass introduced continuous skin, fitted lids and a recessed mouth with individual upper teeth and a tongue. The moustache tips curl back toward the cheeks. [Front, three-quarter and profile clay comparisons](smile-clay.jpg)

The first study and the smile checkpoint shared the same 49 sampled rig poses and 154 body meshes. The apron still hung nearly straight at this stage.

## Modeling references

| Reference | What to build from it |
| --- | --- |
| [Unobstructed body turnaround](body-turnaround.png) | Follow the apron from the waist over the belly in profile. The front sags between the ties, and the open back exposes the jacket tail and trousers. Match the sleeve gathers and the short trouser legs above the clogs. |
| [Head study](head-study.png) | Use the front to place the high inner brows and pushed-up lower lids. In three-quarter and profile, trace the nose, the moustache tips curling back toward the cheeks, and the space between the upper teeth and lower lip. |
| [Original pie-carry turnaround](turnaround.png) | Use the original for the character's proportions, tin depth, thumb placement and the way the forearms settle against the belly. |

The body and head sheets were derived from the original carrying pose after the first model review. The clay comparison tests whether the open laugh reads at the same camera angle and scale with a single material on both sculpts.

## Use the character

Open the [editable Blender model](bram-painted.blend) and press Space to play **Pie waddle**. The pie, crust, filling and tin are individually editable. The tin and both hands follow the coat, so the hips can rock underneath them.

The [animated GLB](bram.glb) contains one 17-joint rig and one in-place walk. At 24 fps, frames 1 through 48 play the two-second cycle. Frame 49 repeats the starting pose. For ground travel at the authored cadence, advance the character **0.4565 metres per cycle**, or about **0.23 m/s**. The preview moves the tiled floor at that speed.

## First study

![Bram's illustrated design, first export and revised export at full-figure scale](review.jpg)

The [original turnaround](turnaround.png) set the apron shape, toque pleats, smile and two-handed grip. The first export washed out the pupils, clogs and filling. Preserving their separate material colors restored the gaze and the red fruit between the pastry strips. A lower apron bib exposes the jacket buttons. Extra room in the hem clears the stepping knee, and the straps follow the dressed shoulders.

![Three-quarter, profile, rear, expression and clay views](views.jpg)

The [first editable model](bram.blend) established the two-handed grip, broad stance and waddle shown in these early comparisons.
