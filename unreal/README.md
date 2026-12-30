# Character room

Open [IdeaLab.uproject](IdeaLab/IdeaLab.uproject) in Unreal Engine 5.8. The startup map places all three textured characters on a neutral checkerboard floor. Press **Play** to use the viewer.

| Control | Action |
| --- | --- |
| **Wick**, **Bram**, **Tansy** | Focus on a character. **All** returns to the lineup. |
| Clip name | Choose the character's animation. |
| **Play** / **Stop** | Start the selected clip or reset it to its first frame. Other characters keep their own playback state. |
| Right-drag / scroll wheel | Orbit / zoom. |
| **Assets** | Inspect the selected character's mesh, skeleton, clips, materials and textures. Select a texture for a preview. During Play in Editor, **Open asset editor** opens the selected Unreal asset. |

| Character | Animation clips | Editable source |
| --- | --- | --- |
| Wick | Lantern idle, Lamptender greeting | [Blender model](../examples/wick/wick.blend) |
| Bram | Pie waddle | [Painted Blender model](../examples/bram/bram-painted.blend) |
| Tansy | Woodland trot, Truffle hunt | [Blender model](../examples/tansy/tansy.blend) |

In the Content Browser, open **Content → CharacterRoom → Characters** to browse the imported assets directly. The placed actors also expose their mesh and clip lists in the Details panel.

On a fresh checkout, build the **IdeaLabEditor** target for **Win64 / Development** with the Unreal 5.8 C++ toolchain. The room uses a small native viewer module and ordinary editable Unreal content.

## Standalone effects room

In GameSkills, build and preview new effects as bare emitters on the model room’s neutral checkerboard stage. Add scenery or display props only when requested.

Open **Content → EffectsRoom → EffectsRoom** and press **Play**. Play opens on the water and lava. Use the number keys to change views.

| Key | View | What to try |
| --- | --- | --- |
| **1** | Original emitters | **F** stops or restarts the fire and smoke. Existing smoke keeps rising. **L** toggles the cyan laser. |
| **2** | Waterfall and lava | Compare the drifting smoke on the left with the white contact plume. **D** diverts the fall so the spray follows the water and steam dies away. **J** toggles water, **K** toggles lava, and **R** toggles the rainbow tint in the spray. |
| **3** | Ocean | Look along the horizon to see the swells cross. The grid is densest near the camera, where it resolves short waves. |
| **4** | Lily pool | **J** stops and restarts the small waterfall. Watch the nearest pads tilt first and the ripples travel on after the last drops land. |
| **5** | Gold firework | **Space** launches or restarts the selected shell and its follow-up. **Z** launches a willow, **X** a chrysanthemum and **C** a ring. [Watch the replay study](firework-replay.mp4). |
| **6** | Oil slick | **Space** ignites one edge. Watch the flame tips lift away and the dark smoke drift past the last burning patch. Press **Space** again to restore the sheen. [Watch the fire and smoke](oil-slick.mp4), [compare the flame revisions](oil-fire-comparison.mp4), or [compare the earlier spread patterns](oil-spread-comparison.mp4). |
| **7** | Storm sea and wreckage | Follow the broken hull section and loose timbers over crossing swells. **Space** triggers lightning and thunder. Press **7** again to reset the debris. [Watch the storm sea with sound](storm-sea-and-wreckage.mp4) or [compare the earlier wet-floor study](dark-storm.mp4). |

Hold **←** or **→** to orbit in views 2–7. [Compare the original and revised ocean, lily pool, and steam](water-revision.mp4) or [watch the original room tour](water-studies.mp4).

### Firework replay controls

| Key | Action |
| --- | --- |
| **P** / **S** | Pause or resume / toggle quarter-speed playback. |
| **[** / **]** | Pause and step backward or forward by one eighth of a second. |
| **Home** / **End** | Pause at the start or end of the same launch. |
| **T**, **G**, **B** | Toggle trails, glitter and crackle. Glitter follows the trails. |
| **M**, **I**, **V** | Toggle smoke, burst lighting and water reflection. The light switch controls spill on the stage and the warm tint in smoke. |
| **H** | Hide or show the controls hint for comparison captures. |

The second shell lights the smoke left by the first. Pause just after the second bloom, toggle **I**, and step backward and forward to compare it at the same time. The water and its gold glints follow the replay clock. Open **M_BurstSmoke** and **M_BurstWater** in **Content → EffectsRoom → Replay** to edit their shading. [Watch the original gold burst](firework.mp4).

The [storm sea and wreckage](storm-sea-and-wreckage.mp4) is the approved GameSkills reference for rough water, breaking whitecaps and floating debris. It uses the ocean study’s horizon grid and fine wind-ripple shading. A traveling-wave model supplies height, slope and water velocity. Each piece of wreckage is a separate Chaos rigid body. Six points on each piece sample the same surface that you see. Submerged points apply buoyancy and drag at their own positions, so a wave hitting one side can roll the hull. [Watch the hull pitch and roll in close-up](storm-wreckage-closeup.mp4).

The contact waterfall uses an animated curved sheet and Niagara spray. Steam emission follows the overlap between its landing point and the lava. The tint in the spray follows the light and camera directions. The separate lily pool simulates falling parcels and a shallow-water surface at 100 steps per second. Each pad samples that surface for height and tilt. The pool advances only while its view is active.

The revised lava is the approved GameSkills reference for molten flow. It has raised folds, cooler banks, and incandescent channels that move fastest down the middle. Press **D** in view **2** to uncover the cooled patch. Fresh lava restores its glow over about four seconds. [Watch the lava close-up](lava-flow.mp4).

The ocean material retains the displaced swells and uses the studio lights for specular highlights. Fine wind ripples fade as they approach pixel size in the distance. The lily-pool renderer builds a continuous waterfall through dense groups of falling parcels and draws separated drops individually. The contact steam uses translucent wisps, upward launch, curl noise, and a crosswind that bends the plume as it rises.

[Compare the same spray with the rainbow off and on](spray-rainbow.png). In the contact view at 1280 × 720 on an RTX 5090, median whole-frame GPU time ranged from 0.85 to 0.86 ms across four 210-frame samples with the tint enabled or disabled.

Open **NS_Flames**, **NS_Smoke**, or **NS_Laser** in Niagara to edit an effect. Select **Effects controls** in the level to adjust the laser pulse period in seconds.

![The laser crossing the rising smoke above the flame emitter on the checkerboard floor](effects-room.png)
