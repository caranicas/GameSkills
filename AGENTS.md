# GameSkills contributor guidance

## Authoring and review

- Give each authoring skill the normal first-pass procedure, assets and required decisions. Put defect examples, diagnostic comparisons and recovery guidance in the scoped review skill or its references. Put mechanically checkable invariants in the existing test or tool that owns them.
- When updating a skill, identify its existing owner and first use. Add a discoverable skill only for a distinct task. Add a reference for guidance needed only during a specific check. Describe one concrete use when changing either.
- Before handing off authored work, use the relevant review below on the saved asset, document or playable result. Fix supported findings within scope and repeat the affected checks. For review-only requests, report evidence and findings.

| Work | Author self-review |
| --- | --- |
| Character or wearable | [Character sculpt review](skills/character-sculpt-review/SKILL.md) for matched model evidence, [3D model review](skills/3d-model-review/SKILL.md) for form, fit or motion, and [surface review](skills/3d-model-review/references/character-surfaces.md) for materials and exports |
| 3D prop, architectural part or surface material | [3D model review](skills/3d-model-review/SKILL.md) for silhouette, fit or motion and [surface review](skills/3d-model-review/references/character-surfaces.md) for materials, bakes and exports |
| 3D scene or environment | [3D scene review](skills/3d-scene-review/SKILL.md) from the intended cameras and playable states |
| Screen, typography or input route | [Focused game playtest audits](skills/game-playtest-audits/SKILL.md) through the normal player route |
| HUD, menu or Unreal UMG screen | [Game UI review](skills/game-ui-review/SKILL.md) (and [UMG review checks](skills/game-ui-review/references/unreal-umg.md) for Unreal), then [Focused game playtest audits](skills/game-playtest-audits/SKILL.md) through the normal player route |
| Controller support, vibration or a selection wheel | [Game controller support](skills/game-controller-support/SKILL.md#prove-it-with-the-real-controller) with a physical controller, and [controller diagnosis](skills/game-playtest-audits/references/controller-input.md) when a press goes missing |
| Display modes, window sizes or aspect ratio | [Game display settings](skills/game-display-settings/SKILL.md#verify-the-handoff) on the real game window |
| Interactive game dialogue | [Game dialogue](skills/game-dialogue/SKILL.md) read-aloud check through the next action, plus [Focused game playtest audits](skills/game-playtest-audits/SKILL.md) for reading load and input routes |
| Gameplay rule, prediction or replay | [Gameplay outcomes and bot predictions](skills/game-playtest-audits/references/gameplay-outcomes.md) with an activating case and a control |
| Unreal effect | [Unreal effects review](skills/game-playtest-audits/references/unreal-effects.md) in Play |
| Unreal project setup | [Unreal project setup handoff check](skills/unreal-project-setup/SKILL.md#verify-the-handoff), [Unreal C++ standards audit](skills/unreal-cpp-standards/SKILL.md#review-and-handoff), and [Unreal shipping readiness audit](skills/unreal-shipping-readiness/SKILL.md#automated-pre-flight-scan) |
| Unreal speed pass | [Performance comparison](skills/game-playtest-audits/references/performance-comparison.md) with alternating before-and-after pairs and visual parity |
| Unreal audio and music setup | [Unreal audio handoff check](skills/unreal-audio-setup/SKILL.md#verify-the-handoff) in headless tests and Play |
| Project documentation | [Game docs handoff check](skills/game-docs-setup-and-retrofit/SKILL.md#verify-the-handoff) |

## Pull request review

Review the committed head against the base, the agreed scope and these repository instructions. Check the repository standards and the agreed behavior as separate passes, and verify that author evidence matches the reviewed revision, asset and runtime.

- For skill and documentation changes, follow the authoring-to-review path, check links, headings and script references, and check that any moved example or regression check still has a clear home. Keep skill script tests beside the script they check (with empty `__init__.py` files in `skills/<skill>/` and `skills/<skill>/scripts/`) and run `python -B -m unittest discover -s skills` (Python 3.11+).
- For code, trace an affected route from normal entry through its state changes. Reuse the owning validation, and check a relevant boundary, adjacent state or regression fixture. When a visible claim depends on runtime, check the scoped review evidence on the same revision.
- For asset and visual changes, compare the accepted references and saved or imported candidate with the scoped review above. Record which claim each capture, clip or playtest establishes. Use the project's normal Editor checks for internal validation and follow its release rules for standalone packaging.
- Report actionable findings and material gaps in evidence. For this repository, do not ask an author to produce a package merely to review a skill or a source change.
