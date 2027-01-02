---
name: game-art-reference-selection
description: Select game art references, author visual families and illustrated dialogue portraits, review figure anatomy, hands and feet, and use approved screen comps and production assets to author player-facing visuals.
---

# Game art reference selection

Match each reference to a decision. Concept art can establish identity and palette. A construction view resolves dimensions, proportions and which side carries an attachment. An accepted model can establish the size of the facets and the finish expected under game lighting. Identify the revision selected by the art owner when several sheets depict the same asset.

| Asset | What to compare |
| --- | --- |
| Character | Register the silhouette and facial landmarks against the character's own turnaround. Use [character sculpt review](../character-sculpt-review/SKILL.md) for the form and [character surface review](../3d-model-review/references/character-surfaces.md) for pigment and shading. |
| Illustrated dialogue portrait | Establish one character and compare close expressions under the same light at the size players see. Follow the [portrait workflow](references/illustrated-dialogue-portraits.md) before expanding the cast. |
| Equipment | Compare the defining parts at game scale. Mount wearable pieces on the dressed character and inspect the attachments and clearance from both sides. |
| Environment or tabletop prop | Check the surface at the player camera's distance. Tie material repeats to physical dimensions so narrow trim and broad panels retain a consistent scale. |
| Animated effect | Select a clip that shows the behavior being judged. For contact, find frames before, during and after separation. Pair the clip with the editable mesh, material or emitter that owns the visible change. Record which revision the owner accepted. |

For each pass, record the editable source, selected reference, and evidence for the decision. Keep trial renders in the project's scratch area. At handoff, record the specific export and revision imported by the engine. Use [3D model review](../3d-model-review/SKILL.md) to isolate a defect in form, paint or light.

The [example gallery](../../examples/README.md) pairs the original construction drawings with editable models, fitted props and animated exports.

## Establish a visual family

Get one representative member approved before expanding an illustration set or a family of screens. Save that revision as the comparison target. Name the roles that carry across the family, such as landmarks, proportions and joint placement for related figures, or title, artwork, content well and actions for related screens. Record the presentation they share and the differences that identify each member.

Use small changes in silhouette, edge shape or material to distinguish themes. Start with the shared construction and use those cues before adding a literal themed prop. For example, rounded glazed trim and squared brushed trim can distinguish two inventory categories while keeping the same title and content roles.

Review a first group together with the [approved reference at delivery size](references/visual-family-review.md) before extending the treatment. For composed screens and frames, also check the [joins and content fit](../game-ui-review/SKILL.md#review-frames-and-panels).

## Implement an approved screen comp

Use the approved image as the construction reference for the screen. Lay out the actual header, list, detail area, art, and actions at the comp's relative positions and sizes. Build the depicted panel silhouettes, border weights, dividers, type hierarchy, and controls. Use the project's default style for details the comp leaves unspecified. Keep the content and controls live so list length, labels, focus and selection come from the game.

Use [interface typography](../interface-typography/SKILL.md) to map the comp's text to existing type roles and check any proposed new family or size step.

Identify the visible art layers before creating assets. When the comp depicts a specific game object, use its production mesh, materials or exact image. Match the reference's placement, framing and lighting with that asset. Author any missing standalone artwork, including with image generation where it suits the art. Keep decorative layers separate from text and input. Verify the implemented details in the [playable comparison](../game-playtest-audits/references/audits.md#compare-the-playable-game-to-an-approved-comp).

When an inset is part of a frame, carry one continuous substrate through the rail and inset using the same texture coordinates. Shape the rim around the inset and reserve room for the widest visible symbol and the hardware across the family. Draw fine rings and flourishes as smooth paths and export them through the intended rasterization and scaling path. Set metal highlight width, intensity and falloff from the approved rarity treatment with representative artwork in place. Check the first saved assembly with the [frame and panel review](../game-ui-review/SKILL.md#review-frames-and-panels) before extending the treatment.

## Check the turnaround

For a new full figure, look for a [seven-view construction sheet](../character-sculpt-review/references/seven-views.md) in one pose. Verify facing directions against the parting, glove or another asymmetric landmark. [Review hands and feet](#review-hands-and-feet) in the selected drawings. Record any substitute drawing and its slot. Keep an approved partial sheet usable by marking the missing directions.

For [Bram](../../examples/bram/README.md), the pie-carry drawing governs silhouette and grip. The empty-handed drawing resolves hidden clothing. Swapping the latter into an overlap measurement would count the different arm pose and missing pie as sculpt errors.

## Review hands and feet

Use the approved pose and character design when reviewing a figure drawing, turnaround or posed render. Inspect every figure in each full-size image. Label grouped detail crops by image, figure and body side. Include enough of the arm or leg and nearby surfaces to judge the join and contact. Use the full image to resolve any ambiguity in a crop.

- Establish the figure's left and right and the view of each palm, back of hand, sole or top of foot. Check thumb and big-toe placement against that orientation, especially on a turned wrist, a fist seen from behind or a foreshortened foot.
- Trace each arm from shoulder through elbow and wrist to hand, and each leg from hip through knee and ankle to foot. Then trace back from each hand or foot to its owner. Look for a missing segment, a second bend in a forearm or a joint implied only by a clothing fold. Compare segment lengths and bend direction with a reference from a similar angle. Allow for foreshortening.
- For a grip, a weight-bearing foot or other contact, check which surface presses, which supports and which passes in front. For example, if a palm supports a tray from below, account for how any fingers visible on top reach around its edge. Check the whole interaction alongside the detail crop. If the pose is still ambiguous, change the view or separate the overlapping shapes and check again.
- Account for the thumb, fingers and toes expected by the design. On an exposed human hand, look for four fingers and one thumb. On an exposed bare human foot, look for five toes. Trace each visible digit from its base through its bends to its tip. Check the overlap that explains partially hidden digits and limbs. Use another available view, a pose reference or the editable source when the image leaves the anatomy uncertain. Record what is hidden by a fist, another form, clothing or framing and any intentional design exception, such as a four-fingered character.

After each edit or regeneration, repeat the full-size and grouped crop checks for every revised image, including both hands and feet on every figure. Compare the entire pose, gesture and contact points with the approved pose or last accepted version. A corrected foot can accompany a lost finger or a changed stance elsewhere in the same image. Check every revised image in its final framing at the intended display size for readable gestures, clear overlaps and intended clipping.

## Effects references

For GameSkills lava, use the [approved flow and quench clip](../../unreal/lava-flow.mp4) for mass, crust and recovery. The [earlier water studies](../../unreal/water-studies.mp4) show the flat strip that prompted the revision. Use [Unreal game effects](../unreal-game-effects/SKILL.md) when authoring or revising the effect.

For the oil slick, use [the spread comparison](../../unreal/oil-spread-comparison.mp4) to judge the path around clean water. Use the original emitter in Effects Room view **1** for the flame core and edge. The [matched flame and smoke comparison](../../unreal/oil-fire-comparison.mp4) shows the moving version through burnout. Keep the accepted spread as a separate reference when changing the flame appearance.
