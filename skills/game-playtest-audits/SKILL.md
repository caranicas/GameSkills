---
name: game-playtest-audits
description: Measure or review a focused game playtest route for gameplay rules, bot predictions, replay resets, replacement coverage, control concurrency, reading load, UI consistency, text density, motion, value separation, missed input, water that looks wrong, or a performance change. Use for a visible or playable symptom, including plain requests for help with water, ripples, puddles, foam or wakes.
---

# Focused Game Playtest Audits

Follow the game repository's maintained launch, input and reset instructions. Choose a route that reaches the reported state and one adjacent state or recovery path when it can distinguish the symptom. Record the build, platform, device, settings, starting profile or save, numbered inputs, expected checkpoint with its source, observed checkpoint and evidence locations. Mark inaccessible steps and any simulated input. Compare runs from the same state and show relevant changes in capture conditions.

Use the engine's normal play or game mode for internal playtests and focused checks on affected routes. Routine source pushes and merges use the project's source and Editor checks. Use a suitable existing package when an approved check depends on standalone behavior, such as cooked asset loading or installer startup. Create a new package only for a requested standalone deliverable or when the project's release rules explicitly authorize one for that check. Record the tested revision and launch mode so each claim reflects the environment exercised.

For a rules change, a bot forecast or a surprising balance result, use [gameplay outcomes and bot predictions](references/gameplay-outcomes.md) before drawing conclusions from win rates. Start with a pair of cases that should differ. Use the game's existing automation for controlled cases and label any steps that bypass normal play.

Pick the requested audits from the [audit procedures](references/audits.md). Match claims to evidence and scope, including the number of runs and coverage gaps. If the project lacks launch or route documentation, use [Game Docs Setup and Retrofit](../game-docs-setup-and-retrofit/SKILL.md) when asked to establish it.

When a controller does nothing or stops partway, follow the [controller diagnosis](references/controller-input.md).

When water looks wrong or a puddle, wake or other water cue is hard to see, follow the [water diagnosis](references/water-diagnosis.md). Start with the reported view and intended look, then pick one comparison.

When a screen or control is being replaced, use the [replacement route comparison](references/audits.md#compare-a-replacement-route). Name the entry point and active screen in each result. Identify any step supplied by a shortcut, fixture or direct service call.

- **Measurements mode** reports the route, observations, counts, units and coverage. Keep cause, design judgments, fixes and estimates out of the report.
- **Review mode** starts with the same evidence, then maps each material symptom to plausible candidates, a cheap comparison that can distinguish them, and cost. State the outcome that would support each candidate, classify untested candidates as hypotheses and distinguish estimated costs from measured ones. For rendering or broader quality symptoms, select relevant rows from the [technique index](references/technique-index.md).

Use the [approved comp comparison](references/audits.md#compare-the-playable-game-to-an-approved-comp) when checking fidelity through a playable route.

Use [playable typography review](references/audits.md#review-playable-typography) for font, size and legibility checks. Use [Unreal effects review](references/unreal-effects.md) for visual behavior, transitions and cost evidence in Play. Use the [performance comparison](references/performance-comparison.md) to check a load-time, frame-time or memory change and its visual parity. During self-review, repeat the affected route after correcting a finding.
