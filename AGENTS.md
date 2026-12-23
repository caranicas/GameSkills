# GameSkills contributor guidance

## Authoring and review

- GameSkills is public, so keep it free of anything that identifies a private project we work on. This covers skills, references, examples, commit messages and PR descriptions. Leave out project, game, character, card, mechanic and screen names, links to project issues and PRs, paths, and numbers copied from a project's runs. Restate each lesson as a general game example, such as "a menu that parses the same data file once for each item it shows." When an example needs a name, use this repository's sample characters, such as Wick, Bram and Tansy.
- Give each authoring skill the normal first-pass procedure, assets and required decisions. Put defect examples, diagnostic comparisons and recovery guidance in the scoped review skill or its references. Put mechanically checkable invariants in the existing test or tool that owns them.
- When updating a skill, identify its existing owner and first use. Add a discoverable skill only for a distinct task. Add a reference for guidance needed only during a specific check. Describe one concrete use when changing either.
- Before handing off authored work, use the relevant review below on the saved asset, document or playable result. Fix supported findings within scope and repeat the affected checks. For review-only requests, report evidence and findings.

| Work | Author self-review |
| --- | --- |
| Character or wearable | [Character sculpt review](skills/character-sculpt-review/SKILL.md) for matched model evidence, [3D model review](skills/3d-model-review/SKILL.md) for form, fit or motion, and [surface review](skills/3d-model-review/references/character-surfaces.md) for materials and exports |
| Screen, typography or input route | [Focused game playtest audits](skills/game-playtest-audits/SKILL.md) through the normal player route |
| Unreal effect | [Unreal effects review](skills/game-playtest-audits/references/unreal-effects.md) in Play |
| Unreal project setup | [Unreal project setup handoff check](skills/unreal-project-setup/SKILL.md#verify-the-handoff), plus BrainFactory's `unreal-cpp-standards` and `unreal-shipping-readiness` audits when available |
| Unreal audio and music setup | [Unreal audio handoff check](skills/unreal-audio-setup/SKILL.md#verify-the-handoff) in headless tests and Play |
| Project documentation | [Game docs handoff check](skills/game-docs-setup-and-retrofit/SKILL.md#verify-the-handoff) |

## Pull request review

Review the committed head against the base, the agreed scope and these repository instructions. Use BrainFactory's [GitHub PR review](https://github.com/caranicas/BrainFactory/blob/cc77685e799bc88c9f33ceb300729098fbe19a8c/skills/github-pr-review/SKILL.md) when available. Check applicable Standards and Spec independently and verify that author evidence matches the reviewed revision, asset and runtime.

- Check every changed file, commit message and the PR description for details that identify a private project. Treat any match as a blocking finding, and ask for a general example in its place.
- For skill and documentation changes, follow the authoring-to-review path, check links, headings and script references, and check that any moved example or regression check still has a clear home.
- For code, trace an affected route from normal entry through its state changes. Reuse the owning validation, and check a relevant boundary, adjacent state or regression fixture. When a visible claim depends on runtime, check the scoped review evidence on the same revision.
- For asset and visual changes, compare the accepted references and saved or imported candidate with the scoped review above. Record which claim each capture, clip or playtest establishes. Use the project's normal Editor checks for internal validation and follow its release rules for standalone packaging.
- Report actionable findings and material gaps in evidence. For this repository, do not ask an author to produce a package merely to review a skill or a source change.
