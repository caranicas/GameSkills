# Review snow and winter weather in Play

Enter the [snowfield](../../../unreal/README.md#snowfield-and-winter-weather) in Play. Reset once, stamp a row of footprints and send the ball across the snow. Watch the leading edge, the stationary trench and the branch after impact. Switch to the weather view and back with refill paused, then restore refill under heavy snow. Capture the same tracks before and after the storm. Compare with an untouched patch in the same shot. Hold a still camera as well as orbiting to judge grain.

| What someone sees | Change one thing | Predicted change and control |
| --- | --- | --- |
| The ball floats, cuts dots, or leaves a painted stripe | Hide and restore tracks at an oblique angle. Replay the same roll at a lower frame rate. | The resting trench should hide and return with the same shape. A continuous rim should survive the slower roll. A nearby drift holds its outline. Check stamp spacing, the collision height sample and the surface normals if the cut fails. |
| Tracks pop out or vanish when changing views | Pause refill, mark one patch and switch both ways. Repeat with refill on in heavy snow. | The first marks survive the round trip. The heavy-snow run softens the rim and lightens the packed floor over time. Marks in the calm control stay readable. |
| A branch looks painted white, or impact makes dust appear from nowhere | Watch a loaded branch before and after impact. Replay with powder hidden. | Its white cap shrinks and particles start where the cap was. With powder hidden, the same cap still sheds. Check the load owner before tuning particle opacity. |
| Everything moves like a snow globe | Toggle falling flakes and spindrift separately while holding wind steady. Stop the ball and wait for its puff to settle. | Falling flakes cross high objects from above. Low ribbons skim the banks. The contact plume finishes after its source stops. The remaining layers retain their own motion. |
| The whole floor sparkles at rest, or the shadow looks like wet paint | Keep the view still in low sun, then orbit slightly and switch to noon. Toggle glints and sky tint separately. | Stable grains stay on the snow. Glints change with angle and disappear with the glint layer. Sky tint changes the shade while the cut still has its shape. Check pixel-size fade and exposure before adding more crystals. |
| Noon and moonlight both look white | Compare the two presets at the same angle with fixed camera exposure, then switch to the neutral room view. | Direct light and sky color separate the presets while the rest of the room retains its exposure. Check the final camera override in Play before retuning snow color. |
| The glow is flat, or the halo looks stuck to the screen | Toggle soft edges in backlight. Orbit the halo preset toward and away from the sun, then switch to whiteout. | Backlit rim highlights fall away while the rim itself stays visible. The ring stays centered on the light direction and fades in whiteout. Keep grading and exposure matched. |

Try the prompt “My tracks vanish when I switch to the storm view. Compare with refill frozen, then let new snow cover the same marks.”

At a fixed camera and resolution, alternate each costly layer on and off after shaders warm. Include billboards at peak storm coverage, the moving ball with tracks, and an idle field. Record CPU mesh work separately from GPU shading and overdraw. Use [performance comparison](performance-comparison.md) for any numerical claim.

Compare the resulting motion against [wobble-fx snow](https://dxu.github.io/wobble-fx/snow/) for contact and settling, and use the IdeaLab clip as a candidate until the owner approves it. Record which shot establishes each claim and include the revision and Play mode.
