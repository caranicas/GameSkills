# Smoke and test harness

Wire fast headless checks, Unreal Automation tests, and an early `Shipping` target gate on day 1 so regressions fail in seconds instead of surfacing before release.

## Verification layers

1. **Headless pure-logic tests.** Test deterministic rules, state machines, cue directors, and data parsers without `UWorld`, GPU, or audio hardware. Keep these fast enough to run on every change.
2. **Unreal Automation and Functional tests.** Place engine-integrated tests in `<Game>Tests` (`DeveloperTool` or `Editor` module), or guard test `.cpp` files in runtime modules with `#if WITH_DEV_AUTOMATION_TESTS`. Cover cue/data manifest resolution, submix wiring, save-game round-trips, and startup map load checks.
3. **Deterministic smoke routes.** Expose repeatable smoke entry points (such as `-smoke` or `-audio-smoke` CLI/PIE modes) that launch from the normal entry map, step core states, emit a compact pass/fail summary, and exit non-zero on failure. Guard runtime smoke harnesses with `#if !UE_BUILD_SHIPPING`.

## PIE first, Shipping gate early

- Use Play in Editor for routine internal verification and playtests; build standalone packages only when a test depends on cooked startup or an authorized release milestone.
- Compile the `Game` target in `Shipping` configuration (for example `Build.bat <Game> Win64 Shipping <Project>.uproject`) early and periodically alongside `Development` so `WITH_DEV_AUTOMATION_TESTS=0`, `UE_BUILD_SHIPPING=1`, `DO_CHECK=0` fallbacks, and `MapsToCook` / `DirectoriesToAlwaysCook` coverage stay green from the start.
- Run the [Unreal C++ standards](../../unreal-cpp-standards/SKILL.md#review-and-handoff) and [Unreal shipping readiness](../../unreal-shipping-readiness/SKILL.md) audits alongside the compile gate to catch unguarded pointers, unguarded runtime tests or smoke code, risky `check()` calls, and uncookable `/Game/` paths before release.
- Pair automated smoke runs with [Focused Game Playtest Audits](../../game-playtest-audits/SKILL.md) whenever visual fidelity, input concurrency, or replacement-route coverage is in scope.

## Build hygiene

- **Live Coding lock across checkouts:** An Unreal Editor session with Live Coding active can block a build from another checkout using the same Editor executable. If UnrealBuildTool reports `"Unable to build while Live Coding is active"`, identify the owning session by its executable and `.uproject` path before closing it (and confirm with its owner if another task or teammate is using it).
- **Do not edit a checkout while building or packaging:** UnrealBuildTool compiles whatever source is on disk, so mid-build edits produce a result that matches no commit. Package from a clean, committed tree, and rebuild if edits slipped in.
