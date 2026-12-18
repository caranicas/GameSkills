---
name: interface-typography
description: Choose typefaces and a shared size scale for games, websites, and apps. Use when designing typography, implementing an approved UI comp, auditing inconsistent text styles, or deciding whether a new font family or size is justified.
---

# Interface typography

Start with the approved design, the existing type styles, and the screens that use them. Inventory roles and the rendered typeface, weight, size, and line height at each source. Use names based on purpose, such as body, secondary information, or dialogue heading. Let different screens reference the same role.

## Choose the families and size steps

- Start with one family for readable body text, controls, labels, and data. Add a second family when an approved display treatment needs a distinct voice. Use two families as the default maximum for new interface systems. An approved existing identity, a required script, or a distinct technical need can justify a third. Check character coverage, numerals and symbols, legibility in context, license, and delivery cost before choosing. Weights and required glyph fallbacks do not create new design families.
- Use eight distinct live screen size steps at most by default. Start smaller when the product has fewer roles. Cover compact information, secondary information, body and controls, section headings, and page or feature titles as needed. Give two roles one size when weight, placement, or spacing distinguishes them. Use deliberate steps large enough to read as hierarchy at the intended display size.
- Keep one scale for the interface. A new screen, hover state, layout breakpoint, or component does not need its own size ladder. Responsive sizing or accessibility scaling can transform the shared scale. Count shared design steps independently of the resulting pixels.
- For a game, audit live menus, HUDs, dialogs, and readers first. Record world text, text rendered into physical props, and lettering baked into art separately. Judge those at the intended camera or asset scale. For approved layouts, compare the game or site against the reference with the actual font and representative content.

## Review the eight-value budget

Count distinct authored values within one property or palette family. Apply the budget to font sizes, spacing, border radii, and shades within one color family. Count a shared value once across uses. Keep computed scaling and asset palettes in their own rendering context.

Flag an existing count above eight or a proposed ninth value for discussion with the owner. Show the count, the affected uses, the existing alternatives and where they fail. Compare reuse, adjustment or retirement of a shared value, and retaining the extra step. Record the agreed reason and scope before adopting the exception. [BrainFactory's shared decision rule](https://github.com/caranicas/BrainFactory/blob/c006218b6400855f87600082a7e95936252a5476/skills/design-consistency/SKILL.md#review-a-ninth-value)

## Decide whether another size is justified

1. Name the specific role and show the problem. Cite the adjacent existing size steps and the pages that use them. Use a real short and long label, the densest credible state, and the smallest supported layout. Include an ordinary reading or playtest size as well.
2. Try the two adjacent steps first. Check normal wrapping, line height, width, spacing, weight, and layout before inserting a value. If an existing step works poorly for its other consumers too, adjust that shared step and verify those consumers together.
3. Add a step only for a recurring role or an explicit design or legibility requirement that still fails with those choices. Record the affected surfaces, the rejected alternatives, and the matched renders or measurements that show why they fail. A label that is a little wider in one component usually calls for a layout fix. If the addition exceeds the agreed budget or changes an approved comp, get the decision recorded before adopting it.
4. Define the new step once with its intended role and usages. Update the shared style owner and the inventory. If it replaces a step, migrate callers and retire the old value once its last use is gone. Check the changed screens for hierarchy, wrapping, clipping, and readable text in their real player or user states.

Example: a 23-unit Back label and a 23-unit deck title can map to different shared steps. Use the default action size for Back and the section or item heading size for the deck title. Test both in place. A proposed 15-unit step between 14 and 16 needs evidence that a required use fails at both sizes after checking its layout.
