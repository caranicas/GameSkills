# Seven-view silhouette review

Use the blockout to find the largest mismatch before adding detail. After each shape pass, compare the reopened candidate and previous saved model against the same drawings. Keep the previous model out of a fresh build when the brief calls for a clean start.

## Pair the views

Follow the selected sheet's order. For a new sheet use front, front three-quarter, profile, rear three-quarter, back, opposite profile and opposite front three-quarter. Choose the rear quarter that exposes the important attachment. Keep the figure uncropped in one pose. Check the facing direction against both profiles and asymmetric details before assigning an angle. A camera orbit at equal intervals rarely matches all the drawings; keep evenly spaced orbit, top and underside views on a separate [nine-view diagnostic sheet](../../3d-model-review/SKILL.md#nine-view-display).

For each missing or repeated direction, show the actual model view in gray and give the reason it is unscored. Never mirror another drawing, reuse one reference file across two views or substitute the model as its own target. If you correct a pairing, rescore both revisions. [Bram carrying the pie](../../../examples/bram/turnaround.png) has three matched directions. His empty-handed pose and the other side's profile cannot supply the remaining four.

## Capture and register

From the skill folder, use [the capture script](../scripts/capture_views.py) with a new output folder and a camera recipe such as this example for a figure two Blender units tall, centered at the origin with its feet at Z zero and facing −Y. Set the actual pose, focus, scale and angles before the baseline capture. The [camera conventions](review-tool.md) also apply here.

```json
{
  "pixels": 768,
  "frame": 1,
  "views": [
    {"angle": 0,    "focus": [0,0,1], "scale": 2.2},
    {"angle": -40,  "focus": [0,0,1], "scale": 2.2},
    {"angle": -90,  "focus": [0,0,1], "scale": 2.2},
    {"angle": -135, "focus": [0,0,1], "scale": 2.2},
    {"angle": 180,  "focus": [0,0,1], "scale": 2.2},
    {"angle": 90,   "focus": [0,0,1], "scale": 2.2},
    {"angle": 40,   "focus": [0,0,1], "scale": 2.2}
  ]
}
```

```powershell
blender -b --factory-startup --disable-autoexec model.blend --python-exit-code 1 --python scripts/capture_views.py -- cameras.json renders --silhouettes
```

The script captures the active scene. Isolate the character, worn parts and intended props in a review copy if the scene includes scenery, effects or a floor. Inspect the alpha in the numbered PNGs. Prepare drawing masks on matching canvases using transparent PNGs or white-on-black grayscale. Remove shadows and paper, retain gaps and leave a clear margin. Verify the masks against the actual art, especially pale hair, fingertips and gaps under props.

Align the drawing to the render by uniform scale and translation using the ground line, height and stable landmarks. Save each transform. Keep the camera and registered drawing fixed across shape passes. Test alternate angles separately. Stretching one axis or centering on the part being corrected hides the discrepancy.

## Measure and replay

Save a list like this as `views.json`. Paths are relative to that file. For a comparison include a `previous` mask on every row, including unmatched ones.

```json
[
  {"view":"Front", "reference":"front.png", "current":"renders/00.png"},
  {"view":"Right-facing 3/4", "reference":null, "reason":"No drawing", "current":"renders/01.png"},
  {"view":"Right-facing", "reference":"profile.png", "current":"renders/02.png"},
  {"view":"Rear 3/4", "reference":null, "reason":"No drawing", "current":"renders/03.png"},
  {"view":"Back", "reference":"back.png", "current":"renders/04.png"},
  {"view":"Left-facing", "reference":null, "reason":"No drawing", "current":"renders/05.png"},
  {"view":"Left-facing 3/4", "reference":null, "reason":"No drawing", "current":"renders/06.png"}
]
```

Run the [scorer](../scripts/silhouette_overlays.py) with Python 3.11+ and Pillow 10.1+. Use new output directories.

```powershell
python scripts/silhouette_overlays.py views.json review
python scripts/silhouette_overlays.py review/views.json replay
```

Compare both `scores.json` files. The saved masks and relative manifest suffice to replay the scores. Keep them with the camera recipe, registration, source art and model hashes, decision and remaining misses. Use the full-resolution masks for the next review. The reduced `overlay.png` is a preview.

## Decide where to work next

Charcoal is shared, teal is drawing only and orange is model only. Each score is 100 × shared area divided by the area covered by either silhouette. Report all slots, matched count, weakest angle, unweighted mean across matched views and change in percentage points. In batches, distinguish the mean across figures from the mean across individual matched angles and count how many individual views clear each target using unrounded values.

Use 75% per view as the working minimum, 80% per view as preferred and 90% mean as a stretch goal. Use unrounded scores. Inspect the weakest view in the render, including overlapping limbs and the space between them, then check neighboring angles for regressions. Confirm final scores from the reopened model and keep fitting estimates and close-up scores separate. After three shape passes, compare the best mean in that window with the mean before it on identical matched views. If the gain is under one percentage point, keep the best visually sound version and record outstanding misses. Otherwise repeat over the latest three passes. Camera tests, crops and rerenders of unchanged geometry do not count as shape passes. These targets guide refinement and do not override owner acceptance.

Check [expression](sculpt-diagnostics.md#a-feature-loses-its-expression-or-shape), [paint](../../3d-model-review/references/character-surfaces.md) and [motion](../../3d-model-review/SKILL.md#check-the-fit-in-motion) independently. An improved overlap can conceal a changed expression or a hand inside a coat. Record owner acceptance separately.
