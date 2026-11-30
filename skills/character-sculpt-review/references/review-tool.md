# Compare two Blender sculpts

Run the bundled host script with Python 3.11+ and Pillow 10.1+. It opens each saved scene in a separate background Blender process, builds a temporary orthographic camera and Cycles light setup in memory, and produces a PNG with reference, previous and candidate columns. Both sculpts should use a common origin, scale and forward direction. The comparison uses the scene active on opening each file.

From the skill directory, run the following using a new output filename.

```powershell
python scripts/review_sculpts.py path/to/review.json path/to/comparison.png --blender "C:/Program Files/Blender Foundation/Blender 5.2/blender.exe"
```

Paths to assets in the recipe resolve relative to the recipe file. Set the focus in world units and scale to the desired orthographic frame height. Angle zero looks along +Y with Z up. Positive angles move the camera toward +X. Crop coordinates are left, top, right and bottom pixels in the original sheet. Each crop is scaled uniformly to fit the tile. Add one view per row. A row can override the default sheet with its own `reference` path, relative to the recipe. Its crop is measured in that image. Optional `elevation` is in degrees above the horizontal and defaults to zero. Register the depicted view before choosing these values.

```json
{
  "baseline": "before.blend",
  "candidate": "after.blend",
  "reference": "turnaround.png",
  "pixels": 480,
  "views": [
    {"label":"Front", "focus":[0,0,1.81], "angle":0, "scale":0.46, "crop":[125,76,264,215]},
    {"label":"Clay", "focus":[0,0,1.81], "angle":40, "scale":0.46, "crop":[1895,76,2034,215], "clay":true, "light_angle":105}
  ]
}
```

The default key sits 35 degrees to camera left. To isolate the light response, repeat a view with the same clay or color setting and a different light_angle. For the final art review, also inspect the saved viewport and intended authored materials and lighting. Geometry, posing and owner acceptance are separate checks. Use full-resolution crops or panel images appropriate to the new character. For a separate oblique drawing, add `"reference": "head-quarter.png"` and the fitted `"elevation"` to that view. Use the complete drawing for a full-figure row and a detail crop for a defect row. Save the exact recipe with the review.
