# Evidence helpers

Use the project's existing runner to drive inputs and record results. Keep product-specific selectors, event names and fixtures with that runner. These Python commands operate on its output locally.

Record the active game mode and ruleset from the running match. When a player route changes, exercise the current entry point through its first decision and commit. An older ruleset can complete the same action through different controls, so label its evidence with the route it exercised.

For a round or turn announcement, trace who owns the turn and which values are sampled at the transition. Choose transitions supported by the game's rules — for example, a reaction, a switch within one side, and a boundary where one side acts twice. If a caption reflects a boundary stat, change that stat later and verify the caption stays intact. In games with reconnect, establish the current state before announcing a new transition.

For first and last choice tests, capture the ordered IDs of at least two distinct offers before input. Record the focused ID after navigation and the ID the game accepted after activation. Exercise a single-offer prompt separately. Both first and last can pass on one button even when the controller never moves focus.

If an expected choice is missing, inspect the state when the prompt opened. Compare the actual target, positions and eligibility effects with the rules that produced the offer. A unit positioned to guard or enable an option at setup can lose eligibility after an earlier action changes the state.

For an expandable list, populate two parent rows and expand one with children. Starting from the focused parent, step through each child to the next parent on the controller. Compare the focused IDs with their order in the rendered frame. This catches layouts that paint the correct order while navigating an older one.

## Compare captures

From the skill folder, run:

```text
python scripts/compare-captures.py before/result.json after/result.json --tag menu-open --crop 80 40 320 160 --output review.html
```

Omit the tag and crop for a full comparison. Each manifest supplies a case name, boolean `reduced_motion_requested`, and a `captures` array with `tag`, `name` (relative PNG path), `width` and `height`. When both runs have the same known scenario and the manifests omit it, pass `--case NAME`. Match other test inputs such as the seed and camera before drawing visual conclusions. The local HTML pairs frames by case, tag, dimensions and motion setting and links to both originals. Missing pairs return a nonzero exit. Different PNG bytes are a review lead.

## Check a recorded transition

For a settled UI decision, choose the action that exercises it, identify evidence that the action actually took effect, and capture the invariant a player cares about. For example, advance a live turn while reading an older entry. Observe the actual turn ID, visible entry ID and its painted Y position relative to the scroll viewport on both frames:

```text
python scripts/check-transition.py before.json after.json --changed /live_turn --same /visible_entry --near /entry_y 0.5
```

Use the field names and coordinate tolerance appropriate to the real probe. For two checkpoints inside one report, pass its path twice and select their objects with `--before-at /steps/2` and `--after-at /steps/3`. Use JSON Pointer escaping for field names that contain slashes. A missing field or violated invariant returns a nonzero exit. Add the check to the normal project validation route once the probe records both states. Human judgements about legibility and physical controller feel remain playtest findings.

For a camera that should stay fixed during a move, hold the viewport size constant and track two well-separated, stationary world landmarks in screen pixels. Record their largest displacement through selection, confirmation and the return move. Track the moving character's feet as well and verify that the character reaches the destination and returns. Matching start and end frames alone can miss a camera jump while a prompt is open.

At the destination nearest the HUD, inspect the character in the captured frame. If a persistent panel covers the character, record the character’s projected bounds and the visible panel’s bounds in the same screen coordinates. Use the overlap to reproduce the defect and check clearance on the return move.
