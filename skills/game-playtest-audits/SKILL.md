---
name: game-playtest-audits
description: Measure or review a focused game playtest route for replacement coverage, control concurrency, reading load, UI consistency, text density, motion, value separation or missed input. Use when a request asks for a reproducible audit or a comparison tied to a visible or playable symptom.
---

# Focused Game Playtest Audits

Follow the game repository's maintained launch, input and reset instructions. Choose a route that reaches the reported state and one adjacent state or recovery path when it can distinguish the symptom. Record the build, platform, device, settings, starting profile or save, numbered inputs, expected checkpoint with its source, observed checkpoint and evidence locations. Mark inaccessible steps and any simulated input. Compare runs from the same state and show relevant changes in capture conditions.

Choose the launch mode that matches the review. For internal source review and playtesting, use the game engine's normal play or game mode and run focused checks on the affected routes. Reserve packaging for an explicitly requested standalone deliverable or a check approved for behavior that depends on a packaged build, such as cooked asset loading or installer startup. A push or merge alone does not call for a package. Record the tested revision and launch mode so Editor observations support Editor claims and packaged observations support standalone claims.

Pick the requested audits from the [audit procedures](references/audits.md). Match claims to evidence and scope, including the number of runs and coverage gaps. If the project lacks launch or route documentation, use [Game Docs Setup and Retrofit](../game-docs-setup-and-retrofit/SKILL.md) when asked to establish it.

When a screen or control is being replaced, use the [replacement route comparison](references/audits.md#compare-a-replacement-route). Name the entry point and active screen in each result. Identify any step supplied by a shortcut, fixture or direct service call.

- **Measurements mode** reports the route, observations, counts, units and coverage. Keep cause, design judgments, fixes and estimates out of the report.
- **Review mode** starts with the same evidence, then maps each material symptom to plausible candidates, a cheap comparison that can distinguish them, and cost. State the outcome that would support each candidate, classify untested candidates as hypotheses and distinguish estimated costs from measured ones. For rendering or broader quality symptoms, select relevant rows from the [technique index](references/technique-index.md).

Use the [approved comp comparison](references/audits.md#compare-the-packaged-game-to-an-approved-comp) when checking fidelity through a playable route. Use the Editor for internal comparisons and the package when the review calls for standalone evidence. BrainFactory's `game-ui-review` skill covers UI authoring, Unreal widget review and capture helpers when available.

For an audit of font families or sizes, use [interface typography](../interface-typography/SKILL.md) to inventory rendering paths, group text by role and compare the existing size steps at the player viewport.
