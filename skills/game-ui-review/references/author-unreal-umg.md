# Author an Unreal HUD or menu

Use the approved comp and current widgets. Match its frame, dividers, typography and control states with production assets and live text. Use the existing DPI rule and a representative screen at the intended authoring resolution. Choose comp assets using [implement an approved screen comp](../../game-art-reference-selection/SKILL.md#implement-an-approved-screen-comp).

- Give the parent region ownership of persistent positions. Reserve a separate slot or overlay for temporary actions. Use Auto for content-sized children, Fill for flexible space and anchors for movement with the viewport. Animate the artwork inside a stable input target.
- Keep layout spacing in slots. Use brushes for static art and slice or tile resizable frames to preserve corners. Use a material when it supplies the intended visible effect. For integrated insets, follow [the comp construction guidance](../../game-art-reference-selection/SKILL.md#implement-an-approved-screen-comp), then [review the assembled frame](../SKILL.md#review-frames-and-panels) at the supported scales.
- Reuse a button widget where its interaction matches. Center icon, gap and caption as a group in the clickable area. Size the layout for the longest actual caption across its states.
- Keep nonmodal panels permeable in empty regions. Give a modal ownership of input and focus. When moving a control to another parent, preserve its input gating and return focus.
- Drive displayed values from their change events and tie deferred callbacks to the lifetime of their owner.

Use the [UMG review](unreal-umg.md) in the playable runtime and verify the normal player route with [Focused Game Playtest Audits](../../game-playtest-audits/SKILL.md). Apply corrections and repeat the affected interactions.
