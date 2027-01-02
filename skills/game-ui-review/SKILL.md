---
name: game-ui-review
description: Review game HUD and menu interactions during design, implementation, or playtesting. Use for fidelity to approved comps, frame and panel fit, action placement, choice visibility, inspector readability, dialogue speaker transitions, motion defects and Unreal HUD or menu authoring.
---

# Game UI review

Before adding a control, walk through a complete decision from the player's normal entry point. Use a real example with several choices. Follow what the player sees, where their pointer or focus goes, how they change their mind, and which input actually spends a resource or advances play.

When an approved comp guides a screen, use [implement an approved screen comp](../game-art-reference-selection/SKILL.md#implement-an-approved-screen-comp) for asset selection and construction, and use the [approved comp comparison](../game-playtest-audits/references/audits.md#compare-the-playable-game-to-an-approved-comp) for the first populated comparison and visual handoff.

For typography choices and audits, use [interface typography](../interface-typography/SKILL.md). Trace live screen text first and compare world, prop, and baked text in their own render paths. Test the adjacent existing size steps before adding a step.

For an evidence-only review, report discrepancies with captures and reproduction steps. Edit assets, controls, or tickets when the request authorizes that work.

Use [UMG authoring](references/author-unreal-umg.md) to build an Unreal HUD or menu. Use the [UMG review checks](references/unreal-umg.md) for the playable self-review or a requested review.

When comparing captures or turning an approved interaction into a repeatable check, use the [evidence helpers](references/evidence-tools.md) on the project's recorded frames and state.

## Give every screen a way back

Build this with the first playable screen, prototypes and test rooms included. Players need it before anything else on the screen is finished.

- Give each screen a way in from a menu, a way back to the screen that opened it, and a route to the main menu. Give the main menu a way to leave the game.
- Make each route work with every supported device on its own. Put a Back control on the screen that a pointer can click and directional focus can reach, and bind the usual cancel inputs to the same action. A cancel key alone leaves out a player who is using only the mouse or doesn't know the key.
- Open the pause menu the same way in every playable place, and keep the main menu one choice away from it.
- On the way back, put focus on the entry the player came from and keep the choices they made.
- When adding a screen, write down what opens it and where Back leads. Put both in the shared menu code so the next screen gets them without extra work.

Before handoff, walk every screen from the main menu and out again, once per supported device with the others untouched. For example, open pause, then the skill tree, using only the mouse. Return to pause, go on to the main menu and quit. A screen that can't be left on one of the devices blocks the handoff. Keep the walk as an automated test when the project has a harness for it.

## Actions and choices

- Teach actions through placement, movement, light, sound and clear control states before reaching for explanatory text. For example, [Bram](../../examples/bram/README.md)'s pie cooling on a lit sill beside an empty plate shows the next action without a caption. If a playtest reveals ambiguity that still needs words, describe the specific problem to the owner before adding copy.
- Play a frequent action from selection through resolution and into the next input. Flag any trip to a distant panel solely to operate on an object already in view. Place that action on or beside the object and repeat the sequence. As temporary controls clear, check that persistent targets stay under the pointer and focus returns near the next choice.
- For a staged choice, try selecting, switching and committing on the object the player is already using. For a command whose first activation fully expresses intent, check whether another confirmation serves any purpose. Preserve deliberate review for consequential decisions.
- Use the current selection and the names of the available options to help players predict what a picker or disclosure opens. When players need to compare options, show enough of the set and its distinguishing details to let them choose directly. Try a later option and change the selection. Keep the candidate distinct from the committed choice.
- On first opening a scrollable picker, let layout settle and check that the entire focused row is visible inside the list. Select an entry near the end, reopen the picker and repeat the check. Compare the row and viewport bounds in the same screen coordinates.
- When inspection and placement share a set of slots, try the same empty slot in both modes. Inspection can omit it while placement still offers it as a legal destination. Remove the last occupant while inspecting and check that its details clear.
- When a prompt interrupts play, check whether players can tell what triggered it, who acted or needs to respond, who or what it affects, and what choosing or passing does. Follow the choice through inspection and back. Check that a ready confirmation reads and behaves like an action, and that an actual wait reads as status.
- When consecutive prompts reuse a picker, trace what each confirmation changes in game state. Try Back before the first commit and again during the follow-up. For example, placing an item can spend it and then open a mandatory choice about its effect.
- When a picker appears to be missing choices, follow the player's actual shortcut or menu route and confirm which content release and profile loaded. Account for built-in, release-specific and saved entries separately. Exercise a short list and a populated list with a compatible saved entry in a disposable profile.
- For a control with a preview and an action, trace each input separately. Move the pointer across adjacent entries, repeat with keyboard or controller focus, open one entry, then back out. Check what the player learns on focus, what opens on activation, and where focus returns. Reading an item's effect should leave it available to use or dismiss.
- Before removing a control, name what a player can do with it and exercise the proposed replacement. A category filter and a toggle for all currently usable items can serve different needs. After removal, check where focus goes, how players back out with each supported input, and what gains the vacated space.
- When a disclosure opens an empty panel, check the other screens that share it. On a screen that still needs it, open the panel and change one setting through the control.

## Readability and evidence

- Give a fact one primary home where the player uses it. Check repeated information across the whole screen. For example, both sides' actions can feed one history, with its latest entry opening the full list. Keep a second presentation when it serves a distinct player decision.
- Read every visible word on the screen, including tile captions, button text, counts, headings, and labels or tooltips supplied on hover or focus. Add or keep a visible label or tooltip (including hover and focus text) only when the owner requests it. Remove text the art or control already says; keep accessible names in accessibility metadata. For example, when an item tile already displays the item's art and name, a compact count badge is enough without repeating the name beneath it, and `+` / `−` controls can replace repetitive add/remove labels when the context is clear.
- Name the question the player opened a panel to answer. Put the answer first, align related lines to a shared edge, and give the description room to wrap. Group short stats together and remove repeated values or art before changing the font size. For a scrollable inspector, open two known entries through the same player control. The short entry should show its final line at rest. Choose a long entry whose content actually exceeds the viewport, use the normal scroll input, and verify its final line and the footer are visible at the end.
- Inspect the whole container with populated, empty and focused controls. Check the painted inner edge, balance of padding, and neighboring controls at the playtest size and a smaller supported size. A button can be clickable while it overlaps the trim. A fit or overlap defect blocks visual approval, and a passing interaction test does not clear a visual blocker; fix clear alignment, clipping or overlap defects and recapture before asking the owner for a visual decision, and escalate with defect evidence if a fix requires a design tradeoff.
- When text is hard to read in the running game, check the font and fallback, effective pixel size, contrast, and render path. Compare native-resolution captures on the affected render paths before choosing a typeface change.
- For a status badge beside buttons, switch between the shortest and widest captions in the displayed font. Check both insets against the painted plate, the gaps on either side of the divider, and the shared vertical center with the buttons. Repeat with the subtitle present and absent to catch a row that moves when its parent recenters. Use widget bounds to locate the badge in a native-resolution screenshot, then measure the painted border and glyph insets on all four sides. A vertically centered text widget can paint its capital letters several pixels above center.
- For jitter or flicker, record continuous movement through entry, overlapping targets, pauses and exit. Find a pointer path that shows the symptom on the reported build and replay it on the candidate. Still images can establish alignment. A motion fix needs evidence over time.
- For announcements linked to a live history, trigger a burst from different actors while the first message is visible. Include a message that wraps. Open history during the burst and check that each event appears once, in order, with the newest identified. While reading an older entry, trigger an update that changes the pinned row's height and check that the same entry stays at the same position on screen.

## Review frames and panels

When frames share a treatment across a family, start with the [matched family comparison](../game-art-reference-selection/references/visual-family-review.md). Inspect each saved assembly with its wells empty, then populated, where both states occur. Follow the substrate and rim through both ends of every inset. Look for steps in the outline, breaks in the highlight and jumps in texture scale, direction or hue. Compare a close crop of each join with the full frame to see whether the inset reads as part of the same surface.

At delivery size, check the shortest and widest real labels in the displayed font and the densest content at the tightest supported layout. Use widget or atlas bounds to locate the asset, then judge centering and measure clearance from its visible ink, including outlines and rings. Check the widest visible symbol against the inset edge and nearest fasteners or ornaments in every variant. Center related content as a group within the painted opening. Transparent atlas padding can hide uneven insets in a bounds check.

Inspect fine SVG rings and path joins in the saved raster after downsampling to normal and smallest supported play sizes. Trace circles, diagonals and the meeting points of curves for stair steps, breaks or thick spots. Use enlarged raster crops to locate the defect and the whole frame at play size to judge its effect. Compare with the vector source to locate a faulty join or sampling loss. After correcting the path or export, repeat the raster and fit checks on the affected variants.

For example, an empty inventory frame can show a continuous rim while the populated frame puts the end of a wide title inside a corner flourish. A short title beside an icon can also read off center even when the title widget is centered. Adjust the title and icon as a group within the painted opening. Recheck actual titles at both extremes in every frame that shares the layout. After a change to a join, repeat the empty and populated checks across the affected set.

## Review dialogue speaker transitions

- Open an existing two-speaker exchange through the normal player route. Pause on each side of a speaker handoff and check that the line, active-speaker cue, portrait and any accent agree. Watch the former speaker settle into listening while keeping their own expression, gaze and persistent marks. Repeat across consecutive lines from the same speaker and through the next player action.
- When a talk has more people than portrait places, play one where two other characters speak before the player's character does. Check that the speaker and whoever they are answering are both on screen for every line. A newcomer takes the place of whoever didn't speak last, and the other one stays where they are. With only two places, keeping one for the player's character fails this check as soon as two other people talk.
- Advance rapidly across the handoff while a blink, speaking motion or portrait transition is still active. Check the intermediate frames and the final line. A delayed update from the previous line can restore a stale mouth pose, accent or portrait. Trace changes to their actor and current line, then replay the same inputs after a fix.
- If outfits vary, put two differently colored actors that share one model on screen together. Change one actor's variant and check that only that actor's world outfit, portrait and speaker treatment respond. Verify both accents against the panel at play size and use the other speaker cues to confirm the active actor without relying on color.

Record the input sequence and a continuous capture for timing. Pair it with actor and line state when a mismatch could come from either the art or the binding. Use [the portrait workflow](../game-art-reference-selection/references/illustrated-dialogue-portraits.md) to compare the saved art at its displayed size.

## When to clarify

Use the latest explicit player decision for equivalent cases. Ask when plausible interpretations would remove a distinct capability, change what one activation commits, expose different information or saved choices, or place a frequent interaction in materially different parts of the screen. Explain the consequence in player terms.

When a player points to a control in a screenshot, build placement comps on that screenshot at the same scale. Show the resting control and the view opened from it, with the surrounding labels and play area visible. Hold the game state constant across alternatives so the player can judge the placement.

When menu grouping depends on how many choices appear together, record a busy playable state that can settle the question. Try reaching a later choice and backing out on the intended input device. Record simulated input coverage separately from a physical controller playtest. If the owner defers grouping until playtest, put that scenario in the ticket alongside the approved first pass.

Resolve alignment, fit, clipping, duplicate labels and unintended movement directly. For a missing option, check the real profile and entry point first. Ask only if the intended set is still ambiguous. Keep proposed designs distinguishable from approved behavior in tickets, and update affected tickets when a later playtest changes the decision.

## Verify the handoff

Before handing off an authored screen or UI change, run [Focused Game Playtest Audits](../game-playtest-audits/SKILL.md) through the normal player route, including the [approved comp comparison](../game-playtest-audits/references/audits.md#compare-the-playable-game-to-an-approved-comp) for comp-driven screens and [playable typography review](../game-playtest-audits/references/audits.md#review-playable-typography) when type styles change. For Unreal HUDs and menus, complete the [UMG review checks](references/unreal-umg.md) in the playable runtime and repeat affected interactions after fixes.
