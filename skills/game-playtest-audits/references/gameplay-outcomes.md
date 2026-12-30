# Gameplay outcomes and bot predictions

Use a small controlled case to decide whether a surprising result comes from the rule, the bot's estimate, the choice it made or the test setup. Keep the expected result independent of the code being checked.

## Start with the rule

1. Name the rule source, build, content release, mode, seed and acting side. Before changing the evaluator, write down the expected target, payment, timing, change and expiry. Flag ambiguous rules for a design decision.
2. Make the effect observable. For knockdown immunity, use the same knockdown attack on a protected and an unprotected target. First prove that the unprotected target falls. A hit that only deals damage cannot show knockdown immunity.
3. Vary one relevant input. For a team buff, try zero, one and several eligible recipients. Check each recipient and an ineligible bystander. For a threshold, test both sides. For a reaction, verify which option was selected, including a pass control when relevant.
4. Restore the same starting state between cases. For limited uses, spend one, check the next cost or refusal, rewind and repeat. Also restore after spending a use. Compare the next action with a fresh run so leaked counters and unconditional resets are visible.

## Locate the first disagreement

| Question | Evidence |
| --- | --- |
| Could the player act? | Record the legal offer and the authority's response in the same saved state. Include resource or inventory changes on rejection. |
| What did the bot predict? | Capture quantities before payment, from the acting side's observation. Compare damage with damage, duration with duration and recipient counts with actual recipients. A preference score alone has no equivalent in the resolved state. |
| What actually happened? | Submit through normal authority, resolve responses and inspect the result at the named boundary. Separate payment from later refunds. Check the result against the rule even when the bot agrees. |
| Why was the move skipped? | Compare legal options with nominations and the final choice. If a direct command succeeds, label it scripted. Check whether the benefit expires before anyone can use it. |

## Turn a strong player's move into a test

Ask what the player or agent expected to gain, which reply they feared and what would change their choice. Reconstruct only the information available to that seat. Keep a discovered tactic separate from the explanation until play confirms it.

From the same decision, compare the unaided bot, the proposed move and a credible alternative. Let normal play resume through the reply and the first turn the investment can pay off. Check the cost elsewhere on the team. A shield can save its wearer while redirecting lethal damage to an ally. If another line works, grade the outcome or repair the setup before tuning the bot.

Reverse one decisive fact and try the idea with another loadout. Report which cases guided the change and which were held back to check transfer. Keep tactical success separate from matched full-game strength.

## Make the result reusable

Keep the smallest failing pair in the project's normal regression suite. For catalog-driven games, enumerate active variants and levels from the tested release. Require a named outcome check for each claimed entry. Exercise the checker with missing evidence and a wrong outcome, including one where the prediction is wrong in the same way.

Report sampled outcomes, compared predictions, unmeasured predictions, and autonomous scenario results separately. Give counts and denominators. One successful example covers only its tested conditions. Rerun the existing scenario set with matched seeds after fixing a defect, then use full matches for balance or performance claims.
