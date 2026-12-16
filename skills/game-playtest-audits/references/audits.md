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

## Report a review

Start each finding with the symptom, normal entry point and evidence. Name the likely candidate changes and the shortest matched comparison that could distinguish them. Hold state and capture settings fixed, take a baseline, change the smallest relevant variable and replay the route through the adjacent state. Record the expected improvement, regression to watch for, and estimate the relevant authoring, runtime, memory, input, accessibility or maintenance cost.

For a missing response when a panel opens, compare the same input sequence immediately before, during and after the transition. If delivery is logged throughout but response resumes at the activation boundary, compare a reversible change to input ownership timing against the baseline. If delivery disappears earlier, inspect focus or binding context first. Test Back and held input on any candidate so a quicker response does not permit an unintended commit.
