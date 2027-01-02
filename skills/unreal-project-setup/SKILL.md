---
name: unreal-project-setup
description: Set up a new Unreal Engine 5.9 project foundation or retrofit an existing Unreal project's module boundaries, subsystems, UI/input shell, settings persistence, and smoke-test harness. Use when bootstrapping a fresh Unreal project, auditing an existing project's technical architecture, or aligning engine setup with project docs.
---

# Unreal project setup

Build on Unreal Engine 5.9 built-in systems first (`Enhanced Input`, `CommonUI`, `AudioModulation`, `MetaSounds`, `Quartz`, `DataValidation`, Subsystems, and the Asset Manager). Add third-party plugins only for a verified gap, and write custom C++ only for domain state, deterministic seams, or retrofit bridges.

## New project

1. **Module, build, and C++ hygiene baseline.** Follow [Unreal C++ standards](../unreal-cpp-standards/SKILL.md) to establish the `<Game>` (Runtime), `<Game>Editor` (Editor), and `<Game>Tests` (DeveloperTool or Editor) module split, `.Target.cs` / `.Build.cs` settings, `.clang-format` / `.editorconfig`, `DataValidation`, per-subsystem log categories, `TObjectPtr` / `ensure()` safety, and `UPrimaryDataAsset` + `TSoftObjectPtr` asset references. When the game benefits from fast headless replay or unit tests, keep pure rules or simulation in a module free of `UWorld` and presentation dependencies.
2. **Subsystems and persistence seams.** Put cross-level services in `UGameInstanceSubsystem`, level-scoped coordinators in `UWorldSubsystem`, and per-player input, UI, or profile hooks in `ULocalPlayerSubsystem`. Persist audio, display, and control preferences through `UGameUserSettings` and player progression through versioned `USaveGame` objects rather than ad-hoc config files.
3. **Plugins and Content taxonomy.** Enable only the plugins the project actively uses in `<Project>.uproject`. Organize `Content/` by feature or domain, register primary asset directories in the Asset Manager, and avoid hardcoded `TEXT("/Game/...")` string paths that break on rename or bypass redirectors.
4. **Wire the core engine pillars.**
   - Set up the native bus hierarchy, mix control, adaptive music seams, and cue manifest with [Unreal audio setup](../unreal-audio-setup/SKILL.md).
   - Set up Enhanced Input layering and the UI navigation stack with the [UI and input shell](references/ui-and-input-shell.md) reference and [Interface typography](../interface-typography/SKILL.md).
   - Give the first menu full screen and windowed modes and lock the picture's shape with [Game display settings](../game-display-settings/SKILL.md).
   - Set up headless logic tests, Unreal Automation tests, deterministic smoke flags, and an early `Shipping` compile gate with the [smoke and test harness](references/smoke-and-test-harness.md) reference.
5. **Build in performance from day one.** With the first screen, adopt these defaults from the [Unreal speed pass](../unreal-speed-pass/SKILL.md), which explains each one and how to measure later costs.
   - A development-only [timing scope](../unreal-speed-pass/SKILL.md#measure-before-changing) at each screen entry, compiled out of `Shipping`.
   - [Shared immutable data loaded and parsed once](../unreal-speed-pass/SKILL.md#remove-repeated-work) per session in a `UGameInstanceSubsystem`, with UI rebuilt only when its revision changes.
   - [Cooked textures with mips](../unreal-speed-pass/SKILL.md#textures-and-images) for shipped art, with atlases only for small repeated UI pieces. Import art this way from the start in a new project. An existing project that decodes images at runtime should measure before converting, as the speed pass describes.
6. **Record the foundation in project docs.** Add the module map, active plugins, launch/build commands, and smoke-test commands to the project index using [Game Docs Setup and Retrofit](../game-docs-setup-and-retrofit/SKILL.md).

## Existing project

1. **Audit before refactoring.** Run the [Unreal C++ standards](../unreal-cpp-standards/SKILL.md#audit-an-existing-project) and [Unreal shipping readiness](../unreal-shipping-readiness/SKILL.md#automated-pre-flight-scan) audits alongside reviewing `<Project>.uproject`, `Config/`, module rules, and subsystem ownership. Separate `Shipping` compile blockers, uncookable runtime paths, and runtime/editor coupling from opportunistic cleanup.
2. **Isolate seams one pillar at a time.** Keep playable routes working while introducing pure state/routing interfaces in front of legacy audio, input, UI, or persistence code so engine-native backends can replace shims incrementally.
3. **Triage deliberately.** Separate pre-release blockers, opportunistic cleanup, and day-1 deferrals using the [Unreal shipping readiness triage rule](../unreal-shipping-readiness/SKILL.md#triage-rule-for-existing-projects) so active production stays shippable.

### Upgrade the engine

Update the project association and build with the destination engine's build tool. Before launching Play, check the generated editor target receipt against the destination engine's `Engine/Build/Build.version` and confirm the startup log reports that version. For example, after an upgrade to 5.9, a `<Project>Editor.target` that still reports 5.8 identifies a stale build even when both C# targets already use `Latest`. Exercise the affected maps from the editor's normal Play route and record which routes passed.

Check the project diff and untracked files after the first editor session. Unreal can write project defaults during startup even when you have not saved a map. Review generated `Config/` changes before staging and exclude local credentials and settings that the migration does not require.

## Verify the handoff

Before handing off a greenfield setup or retrofit milestone:

1. Run the [Unreal C++ standards](../unreal-cpp-standards/SKILL.md#review-and-handoff) and [Unreal shipping readiness](../unreal-shipping-readiness/SKILL.md#automated-pre-flight-scan) audits and resolve newly introduced critical findings or `Shipping` blockers.
2. Compile both the `Editor` (`Development`) and `Game` (`Shipping`) targets cleanly, or document the exact remaining `Shipping` blocker if a retrofit is staged.
3. Run the headless logic/automation suite and verify the primary entry route in Play in Editor.
4. Confirm that each screen entry logs its timing line in a Development run, that the timing helper builds out of `Shipping`, and that shared data loads once per session.
5. Confirm the project docs index matches the committed `.uproject`, module layout, enabled plugins, and smoke-test commands.

Use the [example applications](references/examples.md) to check greenfield and retrofit decisions. For live playable route checks, use [Focused Game Playtest Audits](../game-playtest-audits/SKILL.md).
