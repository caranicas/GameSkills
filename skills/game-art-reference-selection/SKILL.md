---
name: game-art-reference-selection
description: Select game art references and use approved screen comps and production assets to author player-facing visuals.
---

# Game art reference selection

Match each reference to a decision. Concept art can establish identity and palette. A construction view resolves dimensions, proportions and which side carries an attachment. An accepted model can establish the size of the facets and the finish expected under game lighting. Identify the revision selected by the art owner when several sheets depict the same asset.

| Asset | What to compare |
| --- | --- |
| Character | Register the silhouette and facial landmarks against the character's own turnaround. Use [character sculpt review](../character-sculpt-review/SKILL.md) for the form and [character surface materials](../character-surface-materials/SKILL.md) for pigment and shading. |
| Equipment | Compare the defining parts at game scale. Mount wearable pieces on the dressed character and inspect the attachments and clearance from both sides. |
| Environment or tabletop prop | Check the surface at the player camera's distance. Tie material repeats to physical dimensions so narrow trim and broad panels retain a consistent scale. |
| Animated effect | Select a clip that shows the behavior being judged. For contact, find frames before, during and after separation. Pair the clip with the editable mesh, material or emitter that owns the visible change. Record which revision the owner accepted. |

For each pass, record the editable source, selected reference, and evidence for the decision. Keep trial renders in the project's scratch area. At handoff, record the specific export and revision imported by the engine. Use [3D model review](../3d-model-review/SKILL.md) to isolate a defect in form, paint or light.

The [example gallery](../../examples/README.md) pairs the original construction drawings with editable models, fitted props and animated exports.

## Implement an approved screen comp

Use the approved image as the construction reference for the screen. Lay out the actual header, list, detail area, art, and actions at the comp's relative positions and sizes. Build the depicted panel silhouettes, border weights, dividers, type hierarchy, and controls. Use the project's default style for details the comp leaves unspecified. Keep the content and controls live so list length, labels, focus and selection come from the game.

Use [interface typography](../interface-typography/SKILL.md) to map the comp's text to existing type roles and check any proposed new family or size step.

Identify the visible art layers before creating assets. When the comp depicts a specific game object, use its production mesh, materials or exact image. Match the reference's placement, framing and lighting with that asset. Author any missing standalone artwork, including with image generation where it suits the art. Keep decorative layers separate from text and input. Verify the implemented details in the [packaged comparison](../game-playtest-audits/references/audits.md#compare-the-packaged-game-to-an-approved-comp).

## Check the turnaround

For a new full figure, look for a [seven-view construction sheet](../character-sculpt-review/references/seven-views.md) in one pose. Verify facing directions against the parting, glove or another asymmetric landmark. A duplicate profile can leave one side undocumented. Record any substitute drawing and its slot. Keep an approved partial sheet usable by marking the missing directions.

For [Bram](../../examples/bram/README.md), the pie-carry drawing governs silhouette and grip. The empty-handed drawing resolves hidden clothing. Swapping the latter into an overlap measurement would count the different arm pose and missing pie as sculpt errors.

## Effects references

For GameSkills lava, use the [approved flow and quench clip](../../unreal/lava-flow.mp4) for mass, crust and recovery. The [earlier water studies](../../unreal/water-studies.mp4) show the flat strip that prompted the revision. Use [Unreal game effects](../unreal-game-effects/SKILL.md) when authoring or revising the effect.

For the oil slick, use [the spread comparison](../../unreal/oil-spread-comparison.mp4) to judge the path around clean water. Use the original emitter in Effects Room view **1** for the flame core and edge. The [matched flame and smoke comparison](../../unreal/oil-fire-comparison.mp4) shows the moving version through burnout. Keep the accepted spread as a separate reference when changing the flame appearance.
