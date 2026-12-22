---
name: game-docs-setup-and-retrofit
description: Set up a new game's project documentation or retrofit an existing game's scattered design, implementation and playtest records into a compact index. Use when bootstrapping game docs, finding the authoritative records, or organizing a documentation handoff.
---

# Game Docs Setup and Retrofit

Use the project's existing documentation home and naming conventions. Add one entry point that lets a teammate find the current decisions, launch the game and repeat the next relevant playtest. Adapt the [index template](assets/game-docs-index.md) to the records available.

## New game

1. Record the supplied player goal, first playable loop and other approved constraints with their sources. Mark unanswered questions only where they block the next decision or test.
2. Write the smallest route supported by the brief or prototype. Mark planned steps and prerequisites explicitly. If a build exists, follow the documented entry point and record the result.
3. Link to each supporting record that already exists. Add a short section in the index when a fact has no home. Split a section into a separate document once it has an independent audience or update cycle.

## Existing game

1. Start from the project entry point and trace the docs, decisions, release or build instructions, and recorded runs it references. Check actual config or current build behavior when relevant and available.
2. Identify the source and status of each essential fact. Use owner-approved records for intended behavior and versioned observations for implementation. If a build behaves differently from an approved decision, record both with source and revision. If sources conflict within the same role and no authoritative decision resolves them, record the discrepancy as open.
3. Add links to existing homes and only fill gaps from available evidence. Preserve established paths and references when organizing. Distinguish superseded records from current ones when the source establishes that status, and keep history reachable.

When a route changes, update its current entry point, prerequisites and return path together. Link the [replacement comparison](../game-playtest-audits/references/audits.md#compare-a-replacement-route) and keep earlier evidence attached to the screen and revision it exercised.

## Verify the handoff

Before handing off, follow the index from a fresh reader's starting point. Check the links, the source behind each essential decision, and the route's prerequisites, first action and expected result. Mark steps that could only be checked against documentation. Keep owner decisions, observed behavior, proposals and open questions identifiable even when they share a page.

Use the [example applications](references/examples.md) to check how the two paths handle missing and conflicting evidence. For an actual route audit, use [Focused Game Playtest Audits](../game-playtest-audits/SKILL.md). When bootstrapping or retrofitting an Unreal Engine project's technical baseline alongside its docs index, pair this with [Unreal project setup](../unreal-project-setup/SKILL.md).
