# Example applications

These two tabletop fixtures use fictional project inputs. Compare the chosen path, boundaries, and handoff checks against your project.

## New project · Lantern Harbor

**Inputs.** A team is starting a stylized Unreal Engine 5.8 coastal exploration game with mouse/keyboard and gamepad menus, a deterministic tide-cycle simulation, and adaptive bay music. No code or `.uproject` exists yet.

**Walkthrough.** Follow the **New project** path:
1. Split modules into `LanternHarborCore` (pure tide/state logic, no `UWorld`), `LanternHarbor` (Runtime), `LanternHarborEditor` (Editor), and `LanternHarborTests` (DeveloperTool). Apply BrainFactory's `unreal-cpp-standards` baseline (`.Target.cs` latest settings, `.clang-format`, `.editorconfig`, `DataValidation`, subsystem logs).
2. Enable `CommonUI` and `AudioModulation` alongside the built-in `EnhancedInput`, `Metasound`, and `DataValidation` plugins in `LanternHarbor.uproject`. Place tide/audio/save coordinators in `UGameInstanceSubsystem` and settings in `UGameUserSettings`.
3. Follow [Unreal audio setup](../../unreal-audio-setup/SKILL.md) for the Sound Class / Submix tree, Control Bus Mixes, and `UPrimaryDataAsset` cue manifest, and [UI and input shell](ui-and-input-shell.md) for `IMC_Gameplay` / `IMC_Modal` and CommonUI stack focus rules.
4. Add headless tide tests, a startup map automation check, and a `Development` + `Shipping` compile check before feature work scales. Record the module map, plugins, and smoke commands in the docs index via [Game Docs Setup and Retrofit](../../game-docs-setup-and-retrofit/SKILL.md).

## Retrofit · Iron Foundry

**Inputs.** An existing Unreal 5.8 prototype ported from another engine compiles in `Development`, has `UnrealEd` gated inside Runtime `.Build.cs` via `Target.bBuildEditor`, uses hardcoded `TEXT("/Game/...")` `LoadObject` calls with `checkf`, polls raw keys in HUD widgets, and fails to compile in `Shipping` because automation tests are unguarded.

**Walkthrough.** Follow the **Existing project** path:
1. Run BrainFactory's `unreal-cpp-standards` and `unreal-shipping-readiness` audits to separate blockers from long-term refactors.
2. Fix `Shipping` blockers first: wrap automation tests in `#if WITH_DEV_AUTOMATION_TESTS`, wrap runtime smoke harnesses in `#if !UE_BUILD_SHIPPING`, replace `checkf` on dynamic loads with `ensureMsgf` plus safe fallbacks, and verify `MapsToCook` / `DirectoriesToAlwaysCook`.
3. Introduce clean seams one pillar at a time without breaking existing playtests: move HUD key polling onto `EnhancedInput` mapping contexts and bridge legacy audio playback using [Unreal audio setup](../../unreal-audio-setup/SKILL.md).
4. Defer splitting `UnrealEd` out of legacy classes or mass-renaming `Content/` until a scheduled milestone, and record the current state and remaining debt in the project docs index.
