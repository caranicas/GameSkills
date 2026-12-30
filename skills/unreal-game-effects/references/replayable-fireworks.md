# Author a replayable firework

Use a neutral stage with a dark, legible sky, a visible launch point and a strip of water in frame. Pick one shot that includes takeoff, the open shell and the last ember. Include the mirrored bloom when choosing the camera height and tilt. A shot that fits the airborne shell can still cut off its reflection. Use the [wobble-fx fireworks breakdown](https://github.com/dxu/wobble-fx/tree/main/fireworks) as a visual study of what each layer contributes. Build original motion and materials for the target camera.

## Shape the shell

- **Willow.** Give the stars (the burning points) time to hang, then make their long gold paths bend downward. Keep the spark heads small enough that the trails read as individual branches.
- **Chrysanthemum.** Send stars in every direction at similar speeds. Keep the burst round at first, then let its shorter trails curve, cool and break up.
- **Ring.** Send stars outward in a tilted plane. Keep the center open at the intended camera. Orbit to show the ring narrow and reopen.
- **Glitter** is a trail breaking into brief points. **Crackle** is a short scatter of smaller sparks near the end of a star's burn. Offset them by seed so they fire at different moments.

## Construct and compare the layers

1. Store launch time, seed, origin and pattern. Evaluate the launch, stars and their trails at the requested time. Sample the same path a short time earlier for each trail segment. Use drag to slow the opening, gravity to turn the paths down and a brightness envelope to cool the stars.
2. Give each smoke puff a fixed birth position and time, then expand and drift it with age. Use one burst brightness envelope to drive both the scene light and the warm tint on smoke within reach. When procedural mesh vertex channels carry phase, age or other numeric inputs, explicitly use linear encoding on section creation and updates. Place a second burst so it lights an older puff. Check the gap between bursts, when the cloud remains and the light is gone.
3. For a single camera study, mirror sparks over the water level and project their highlights onto the plane. Stretch and break the highlights with ripples evaluated at replay time. Keep the ripple pattern moving when there are no sparks. For water with moving opaque reflections or variable viewing height, choose a reflection method using the [water studies](water-and-contact.md).
4. Give Play controls for pause, slow motion, backward and forward steps, and independent trail, glitter, crackle, smoke, light and reflection switches. Stepping past a puff's birth must remove it. Returning to the same time must recover it in the same place. Store births and seeds rather than the state at each rendered frame. Clear the replay and its effect components when leaving the view.

Use the [IdeaLab gold firework](../../../unreal/README.md#standalone-effects-room) as an editor demonstration and its replay clip as a review example. Use the [firework review](../../game-playtest-audits/references/replayable-fireworks.md) to compare the same launch with one layer toggled.

For dense shows, cap the number of overlapping shells before increasing star count. In IdeaLab, two chrysanthemum bursts can contribute up to 265 stars with nine trail samples per star. The study caps the smoke at 46 puffs and the burst lights at two. Real lights can touch many pixels and translucent puffs can cover the same pixels repeatedly. Try a short light radius, one shared light, or a material glow. Reduce puff overlap before shrinking the whole plume. Resample distant trails less often and use fewer ripple glints outside the focus area. Measure after each change through the same camera and timeline.

Sample request. Build a willow over a dark water plane. Make the next burst light the old smoke, and let me pause on that moment and compare smoke lighting and water glints separately.
