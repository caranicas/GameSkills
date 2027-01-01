# GameSkills

GameSkills is a workshop for game art and Unreal experiments. Open [IdeaLab](unreal/IdeaLab/IdeaLab.uproject) in Unreal Engine 5.8 and press **Play** to inspect Wick, Bram and Tansy together in the checkerboard character room.

Use the [contributor guidance](AGENTS.md) to choose a first-pass workflow, run the scoped self-review and review the committed change.

## Game experience design

Start with “Help me come up with a game,” “Turn this idea into something playable,” or “Make this moment in my game feel better.” [Game Experience Design](skills/game-experience-design/SKILL.md) helps you picture what a player does, make visual choices with concept art, and plan the first playable test.

Ask with `$game-experience-design` in Codex when the skill is installed, or paste the [guided creation prompt](skills/game-experience-design/assets/guided-creation-prompt.md) into a new chat. Use the [creative brief](skills/game-experience-design/assets/creative-brief.md) and [game-building prompt](skills/game-experience-design/assets/game-building-prompt.md) templates to carry your decisions into a prototype.

## Game documentation and playtesting

| Task | Skill |
| --- | --- |
| Start a game's documentation or organize an existing project's scattered sources | [Game Docs Setup and Retrofit](skills/game-docs-setup-and-retrofit/SKILL.md) |
| Build a playable screen from its approved comp and source its visible artwork | [Implement an approved screen comp](skills/game-art-reference-selection/SKILL.md#implement-an-approved-screen-comp) |
| Author or review game HUDs, menus, Unreal UMG screens, and interaction cues | [Game UI review](skills/game-ui-review/SKILL.md) |
| Add controller support, vibration, selection wheels and button prompts, and prove them on a physical controller | [Game controller support](skills/game-controller-support/SKILL.md) |
| Add full screen, borderless and windowed modes, window sizes and a locked aspect ratio to a game's first menu | [Game display settings](skills/game-display-settings/SKILL.md) |
| Write game dialogue in each character's own voice, and review it through the next action | [Game dialogue](skills/game-dialogue/SKILL.md) |
| Choose interface fonts, consolidate type sizes, or justify a new step | [Interface typography](skills/interface-typography/SKILL.md) |
| Check typography or compare the playable screen with its approved comp | [Playtest review procedures](skills/game-playtest-audits/references/audits.md) |
| Check a rule, bot prediction or replay before a balance study | [Gameplay outcomes and bot predictions](skills/game-playtest-audits/references/gameplay-outcomes.md) |
| Measure a repeatable player route or review a specific symptom and compare candidates | [Focused Game Playtest Audits](skills/game-playtest-audits/SKILL.md) |
| Look up rendering or game quality techniques by an observed symptom | [Rendering and quality technique index](skills/game-playtest-audits/references/technique-index.md) |

## Unreal project setup

| Task | Skill |
| --- | --- |
| Bootstrap a new Unreal Engine 5.8 project foundation or retrofit an existing project's modules, subsystems, UI/input shell, and smoke harness | [Unreal project setup](skills/unreal-project-setup/SKILL.md) |
| Establish and audit Unreal C++ conventions, module layout, formatting, pointer safety, and advisory load-time hotspots | [Unreal C++ standards](skills/unreal-cpp-standards/SKILL.md) |
| Audit Shipping build compilation, debug/test stripping, release Config defaults, cooked asset coverage, and Content hygiene | [Unreal shipping readiness](skills/unreal-shipping-readiness/SKILL.md) |
| Speed up loading, frame time or memory without changing visuals or behavior | [Unreal speed pass](skills/unreal-speed-pass/SKILL.md) |
| Set up an Unreal Engine 5.8 audio mix graph, adaptive music architecture, and cue manifest, or retrofit legacy playback | [Unreal audio setup](skills/unreal-audio-setup/SKILL.md) |

## Unreal character room

Select a character to orbit it, play or stop one of its animations, or inspect its mesh, skeleton, materials and textures. [Room controls and asset locations](unreal/README.md)

## Unreal effects room

Build [Unreal game effects](skills/unreal-game-effects/SKILL.md), including Niagara emitters, water surfaces and lava contact. Use the [effects review](skills/game-playtest-audits/references/unreal-effects.md) to verify the result in Play. The [effects room guide](unreal/README.md#standalone-effects-room) has Play controls and comparison clips. The [revised lava](unreal/lava-flow.mp4) is the approved reference for this project's molten flow.

## Character art

The character studies show how to compare a model with its turnaround, judge silhouette and fit, and use clay, paint and lighting to diagnose a surface. [Wick](examples/wick/README.md) shows how equipment fits a moving figure. [Bram](examples/bram/README.md) shows how to review a smile in clay. [Tansy](examples/tansy/README.md) shows how to match a creature’s profile to its drawing.

![Bram’s design, previous sculpt and painted model](examples/bram/paint-review.jpg)

| Task | Skill |
| --- | --- |
| Select the design and construction references for a character, worn item or prop | [Game art reference selection](skills/game-art-reference-selection/SKILL.md) |
| Build or reshape an editable 3D character, prop or architectural asset | [3D model authoring](skills/3d-model-authoring/SKILL.md) |
| Diagnose a silhouette, fit or shading defect | [3D model review](skills/3d-model-review/SKILL.md) |
| Compare seven silhouettes, find the weakest angle and replay a saved review | [Seven-view overlays](skills/character-sculpt-review/references/seven-views.md) |
| Compare a sculpt, its clothing and worn equipment against the accepted reference model for the character set | [Character sculpt review](skills/character-sculpt-review/SKILL.md) |
| Author Blender materials, UV projections, textures and bakes for characters, worn equipment and props | [Character surface materials](skills/character-surface-materials/SKILL.md) |
| Diagnose projection bleed, lost markings or export discrepancies | [Character surface review](skills/3d-model-review/references/character-surfaces.md) |
| Author low-poly topology over a dense shape study | [Image-to-3D retopology](skills/image-to-3d-retopology/SKILL.md) |
| Build an original character from a turnaround | [Original game character](skills/original-game-character/SKILL.md) |
| Block out, stage and light a 3D environment across playable states | [3D scene authoring](skills/3d-scene-authoring/SKILL.md) |
| Evaluate framing, scale, lighting, occlusion and transitions in a composed 3D scene | [3D scene review](skills/3d-scene-review/SKILL.md) |

The [example gallery](examples/README.md) includes the turnarounds, editable models, animations and review images. The [asset manifest](sources.json) lists the example files and their checksums.
