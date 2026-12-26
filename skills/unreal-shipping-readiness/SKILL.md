---
name: unreal-shipping-readiness
description: Audit an Unreal Engine project for Shipping build compilation, debug/test stripping, release Config defaults, cooked asset coverage, and Content footprint before public playtests or release. Use when preparing a Shipping build, triaging pre-release Unreal debt, or setting up release hygiene checks.
---

# Unreal shipping readiness

Unreal `Development` builds hide problems that break or degrade `Shipping` builds: `WITH_DEV_AUTOMATION_TESTS` becomes `0`, `UE_BUILD_SHIPPING` becomes `1`, `DO_CHECK` becomes `0`, and unreferenced assets are omitted from cooked PAKs. Run this audit early in production and before every public release candidate.

## Automated pre-flight scan

Run the bundled read-only audit script ([audit_unreal_shipping.py](scripts/audit_unreal_shipping.py)) from this skill directory against the Unreal project root:

```bash
python <skill-dir>/scripts/audit_unreal_shipping.py /path/to/UnrealProject [--fail-on-blockers]
```

The script checks:
1. **Unguarded automation tests in runtime modules:** Every `.cpp` in a Runtime module containing `IMPLEMENT_SIMPLE_AUTOMATION_TEST` or `IMPLEMENT_COMPLEX_AUTOMATION_TEST` must be guarded by `#if WITH_DEV_AUTOMATION_TESTS` (or `#if WITH_AUTOMATION_TESTS`). Tests in non-runtime modules (`Editor`, `DeveloperTool`, `UncookedOnly`) are skipped automatically.
2. **Unguarded smoke/probe code in runtime modules:** Diagnostic, smoke, and probe `.cpp` files in Runtime modules should be wrapped in `#if !UE_BUILD_SHIPPING` (after the primary `#include` for unity/PCH compatibility) so dev harnesses never compile into player binaries.
3. **Shipping-unsafe `check()`/`checkf()` on dynamic loads:** Flag `check`/`checkf` calls near `LoadObject`/`StaticLoadObject`/`LoadClass` or `LoadFileTo*` in runtime code. In Shipping (`DO_CHECK=0`), `checkf` is compiled out and silently falls through to a null dereference—replace with `ensureMsgf(...)` plus a safe fallback.
4. **Release `Config/` defaults & cook coverage:** Inspect `Config/DefaultGame.ini` and `Config/DefaultEngine.ini` for `BuildConfiguration`, `ProjectVersion`, enabled `[debug]` flags, `GameDefaultMap`, and `MapsToCook` / `DirectoriesToAlwaysCook` coverage of every runtime hardcoded `/Game/...` string path.
5. **Content and PAK hygiene:** Report total `Content/` size by folder, largest `.uasset` files to catch uncompressed textures or unoptimized high-poly meshes, `Content/Developers/` leakage, spaces or non-ASCII characters in asset paths, `_copy`/`temp`/`WIP` names, unsmudged Git LFS pointer files, and tiny `.uasset` files that may be unfixed redirectors. `audit_unreal_shipping.py` distinguishes unsmudged Git LFS pointers from tiny redirector `.uasset` files and excludes pointers from the redirector count. When any pointers are present, it prints a note because Content size and redirector checks require smudged LFS assets.

## Manual verification checklist

1. **Compile `Shipping` explicitly:** Build the Game target in Shipping with Unreal Build Tool (`Build.bat <Game> <Platform> Shipping -Project=<Project>.uproject` or the project build wrapper script). Never assume a green `Development` build compiles in `Shipping`. By default, UBT Adaptive Non-Unity Build excludes uncommitted modified `.cpp` files from unity files. Verify preprocessor-guard changes such as `#if !UE_BUILD_SHIPPING` and `#if WITH_DEV_AUTOMATION_TESTS` with `-ForceUnity -DisableAdaptiveUnity`, or after committing, to catch unbalanced guards and unity collisions.
2. **Verify debug & console stripping:** Confirm cheats, debug consoles, and smoke CLI flags are inactive in the compiled `Shipping` binary (even if a config flag is toggled).
3. **Check Size Map & Reference Viewer in Editor:** Inspect any `Content/` top-level directories with zero code references and outside `DirectoriesToAlwaysCook`, plus the largest textures and meshes reported by `audit_unreal_shipping.py`.
4. **Validate packaged clean-profile launch:** Run the packaged `Shipping` build with a fresh user profile (no local repo checkout on disk) to verify no runtime code depends on `FPaths::ProjectDir()` or unstaged developer files.

## Triage rule for existing projects

When auditing a project mid-production, separate findings into:
- **Fix now (pre-release):** Shipping compile blockers, unguarded runtime test/smoke files, `checkf` on dynamic asset loads, uncookable runtime `/Game/` paths, `Developers/` leakage, and Shipping debug exposure.
- **Fix opportunistically:** Oversized assets confirmed by Size Map, `LogTemp` cleanup, and incremental formatting on touched files.
- **Defer to day-1 standards:** Full module splits and mass asset renames—record them in [Unreal C++ standards](../unreal-cpp-standards/SKILL.md) for the next project rather than destabilizing a shipping game.
