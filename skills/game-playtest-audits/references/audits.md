# Focused playtest audit procedures

Select the requested rows and define the route before collecting evidence. Use the same build, scene, profile, viewport, input device and settings for repeat runs. Record any deliberate variation. Include a representative busy state when the symptom depends on several things happening together.

| Audit | Exercise | Record in measurements mode |
| --- | --- | --- |
| Simultaneous controls | Replay each action alone, then overlap them where the route calls for both. Swap press and release order and repeat with each relevant device or supported mapping. | Actions, bindings, active context, overlap interval, and each observed state change. Give counts per sequence and device. |
| Reading load | Follow the decision from first exposure through selection, confirm or back-out, and return. Include time-limited prompts and competing messages where present. Define required text from the information the task actually uses. | Required text units, words, screens or scrolls to reach them, time visible, and concurrent tasks. If timing people, give sample size, familiarity and observed read or decision times. |
| UI style inventory | Sample representative screens and component states such as default, focused, selected, pressed and disabled at supported sizes. Use style identifiers when available. | Roles, states, style sources, visible font, color, spacing, borders and motion, plus occurrences or screenshots. Record unresolved style sources as unknown. |
| Text density | Capture the same populated panel at relevant sizes and locales. Check the resting and scrolled states. Use the actual content area as the denominator. | Visible words and lines, text-area fraction if measured, viewport dimensions, wrapping, clipping and offscreen lines. State the bounds and counting method. |
| Transition and input motion | Record the resting state, entry, gesture or focus movement, interruption or reversal, and settled state. Keep pointer or focus and affected targets visible. | Timestamp or frame for motion onset and settle, hit-target or focus displacement, and any jump, flicker or overshoot with its location. Include capture rate or timestamp resolution. |
| Value separation | Sample adjacent target and background regions in a matched capture at the intended viewing scale. Repeat across relevant backgrounds, motion frames and lighting states. | Region coordinates, sample method, grayscale or luminance values and differences, plus original color captures. For a contrast ratio, state the calculation and sampling assumptions. |
| Input gaps | Attempt the normal path, boundary timing and recovery through transition, focus or context changes. Compare known input delivery with the first visible or logged response. | Input timestamps and source, response timestamps or no response within a defined observation window, trial counts, and whether input delivery was confirmed. Mark camera-only timing as such. |

For timing claims, use synchronized input and output timestamps where available. If input delivery cannot be observed, report the visible response and the input evidence you have. Record the frame interval separately from elapsed time when frame pacing varies.

If a second press arrives before a response, report the bounds and leave attribution open. For a comparison that needs to attribute the response, replay one press per reset trial with the same observation window.

## Compare a replacement route

1. List the player outcomes each route must support. While both paths exist, run the original and replacement on the same build with separate copies of the same starting profile. If that is impossible, record the two revisions and any untested steps.
2. Start at the normal player entry. Record the active screen, offered action, input target and resulting state. For an edit, verify the same record changed, try backing out with an unsaved change, and reopen in a fresh process to check what persisted.
3. Exercise a transition that could hide or redirect input. Compare the target before and after opening a panel, resizing or returning from inspection. Record visibility, focus or pointer reachability, and the accepted action separately. Keep the first failed attempt even if retry succeeds.
4. After removal, repeat the supported route on the delivered build. Record any coverage gaps alongside the passing steps.

For example, a shortcut that opens a loadout editor can verify editing. To verify menu entry, start from the main menu and follow the visible choices. If a test then starts a match through a service call, the player-facing Start button still needs a separate check.

## Review playable typography

Inventory the actual typeface, fallback where applicable, authored role and displayed size for live menus, HUDs, dialogs and readers. Record world text, physical prop text and lettering baked into art separately. Judge each at its intended camera or asset scale.

Check hierarchy, clipping, wrapping and readability with short and long labels, the densest credible state, and ordinary and minimum supported viewports. Compare an approved layout against the reference using actual fonts and representative content. When two adjacent sizes fail, record whether changing width, spacing, weight or layout resolves the issue.

### Review the eight-value budget

Count distinct authored values within one property or palette family. Apply the budget to font sizes, spacing, border radii, and shades within one color family. Count a shared value once across uses. Keep computed scaling and asset palettes in their own rendering context.

Flag an existing count above eight or a proposed ninth value for discussion with the owner. Show the count, the affected uses, the existing alternatives and where they fail. Compare reuse, adjustment or retirement of a shared value, and retaining the extra step. Record the agreed reason and scope before adopting the exception. [BrainFactory's shared decision rule](https://github.com/caranicas/BrainFactory/blob/c006218b6400855f87600082a7e95936252a5476/skills/design-consistency/SKILL.md#review-a-ninth-value)

<a name="compare-the-packaged-game-to-an-approved-comp"></a>

## Compare the playable game to an approved comp

1. Pin the approved image and the decision it represents. Identify which parts specify layout and art direction, which depict an existing asset, and which are example data. Record the actual runtime asset paths for depicted game objects. Check the project's [art reference selection](../../game-art-reference-selection/SKILL.md) before treating an illustration as a production asset.
2. Follow the normal player route to a state comparable to the comp. Use the engine's play or game mode for internal review. When the review requires standalone evidence, launch the package selected for that review. Match viewport size, framing, selection and the open panel. Save the full frame, then crop details such as title, row rules, corners, labels and selected states as needed. Repeat at the smallest supported size with real long labels and busy content.
3. Check that existing characters, cards, and props are the production assets for that scene or print. Check original art layers at their rendered size and verify that labels, states and interactive controls update independently of the art.
4. For a physical interface, compare fixed landmarks across the room and interaction cameras. Check prop scale, attachment points, surface contact and shadows. Exercise the interaction and return before judging a single still as evidence of continuity.
5. Record the reference revision, tested game revision, launch mode, route, capture conditions, meaningful visual discrepancies, and supported input exercised. Include the package identifier for a standalone run. Keep visual fidelity, functional behavior and owner approval as separate results. An accepted visual departure can replace the target once recorded with the feature decision.

## Report a review

Start each finding with the symptom, normal entry point and evidence. Name the likely candidate changes and the shortest matched comparison that could distinguish them. Hold state and capture settings fixed, take a baseline, change the smallest relevant variable and replay the route through the adjacent state. Record the expected improvement, regression to watch for, and estimate the relevant authoring, runtime, memory, input, accessibility or maintenance cost.

For a missing response when a panel opens, compare the same input sequence immediately before, during and after the transition. If delivery is logged throughout but response resumes at the activation boundary, compare a reversible change to input ownership timing against the baseline. If delivery disappears earlier, inspect focus or binding context first. Test Back and held input on any candidate so a quicker response does not permit an unintended commit.
