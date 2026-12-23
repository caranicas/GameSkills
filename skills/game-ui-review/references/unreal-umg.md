# Reviewing Unreal UMG

Identify the engine version and which screens use Widget Blueprints, native UMG or Slate. For a generated widget, follow the authoring recipe through the saved asset to the runtime caller. Name the revision and screen an observation covers. [Epic's UMG best practices](https://dev.epicgames.com/documentation/unreal-engine/umg-best-practices-in-unreal-engine?lang=en-US)

## Layout and art

- For a comp-driven screen, match the painted frame and control treatments as well as the layout bounds. Check clipped corners, dividers, type hierarchy, icon spacing and normal, focused, selected and disabled visuals. Compare resizable art and live text at the supported viewport sizes. Use [implement an approved screen comp](../../game-art-reference-selection/SKILL.md#implement-an-approved-screen-comp) to choose the source of each image and the [approved comp comparison](../../game-playtest-audits/references/audits.md#compare-the-playable-game-to-an-approved-comp) to compare the finished screen.

- Find the reference resolution and DPI rule. Open a representative screen in Designer at the intended 1.0 authoring scale, then compare a smaller supported viewport in play. Verify the actual slot allocation, text wrapping and focus target.
- Compare persistent positions before and after a temporary action appears. A row that centers before play and uses a bottom inset during play can look balanced in both frames and still jump on activation.
- Inspect the parent slot when a widget stretches or clips. For a hover lift or fan, park the pointer on an overlap and check that the same choice stays hovered as the artwork moves.
- Trace an image from its visible pixel bounds and sampled UV region through import settings to its displayed size. Inspect resizable corners and check cooked dimensions before claiming a memory saving.
- Try the longest real caption, including the selected or confirmation wording, and check the painted insets in idle, focused and pressed states.
- For a nonmodal panel or menu that allows background interaction, click an item and then a control visible through an empty part of the panel. If the underlying control misses the click, inspect its Slate hit path. For a modal, verify that the same background click cannot trigger gameplay.
- When moving a control to another layout parent, trace which ancestor disables it while a modal owns input. Open the modal through the normal player route, verify the moved control is effectively disabled and focus belongs to the modal, then close it and check both reachability and return focus.

## Verifying a transition in the playable runtime

- When a Slate probe checks a child from its parent's tick, the child's hit region may still be missing for that frame. Check the live target after paint. Exercise introductions, transitions and modal input. Close the owner and check whether any deferred callback still runs.
- Compare the hit path before and after a resize or panel change. An empty button can request zero content size and still fill a slot. Check the arranged and painted rectangles, the actual input target and the resulting action before judging reachability.
- Check the first screenshot's actual pixel dimensions and open it before accepting a visual smoke run. Unreal's offscreen viewport can be smaller than the requested resolution. A display-size warning may cover the whole game while scripted actions keep succeeding behind it. If that happens, rerun in a supported window and check the new frames against the game's minimum size.
- Use the same viewport and game state on both sides of the triggering input, changing only what the interaction requires. Compare the painted bounds of each persistent control. A visible, disabled widget still has a position, so read its paint geometry even when hit testing excludes it.
- Test what each kind of evidence can establish. Inspect the rendered frame for legibility and a visible cue on each offered choice. Click through the effect to verify which action fires. For a pulse, sample several frames in normal and reduced motion and open a menu that takes input. A visible overlay with zero opacity can pass a visibility check.

## Updates and profiling

- Trace one displayed value from its change event to the widget. Follow the idle path too, including bindings, native Tick and timers. A revision guard on the main refresh can coexist with a second path that walks children or rebuilds brushes every frame. For animated feedback, exercise start, expiry, a later update and reduced motion.
- Use Widget Reflector to inspect actual geometry and hierarchy. Compare equivalent idle and active states with scoped counters or Slate Insights when making a performance claim. Check the effective global or local invalidation configuration before adding a cache to a stable subtree. Recheck that a genuine state change repaints it. [Epic's invalidation guide](https://dev.epicgames.com/documentation/en-us/unreal-engine/invalidation-in-slate-and-umg-for-unreal-engine) · [Slate Insights](https://dev.epicgames.com/documentation/unreal-engine/slate-insights-in-unreal-engine)

Report what the source establishes, what was observed in Designer or in play, and what still needs measurement. Editor shortcuts and preview backgrounds are authoring aids. A cleanup finding should identify a concrete cost, behavior or mismatch to verify.
