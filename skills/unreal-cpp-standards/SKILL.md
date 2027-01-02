---
name: unreal-cpp-standards
description: Establish and audit Unreal Engine C++ conventions, module layout, formatting, static analysis, logging, asset-reference hygiene, and advisory load-time hotspot scans. Use when bootstrapping a new Unreal C++ project, setting up clang-format or UBT static analysis, reviewing Unreal C++ code quality, or cleaning up UE5 coding debt.
---

# Unreal C++ standards

Follow Epic Games' official C++ Coding Standard for code and the Gamemakin UE5 Style Guide (`ue5.style`) for Content naming. Set up mechanical enforcement on commit #1 so formatting drift, unsafe pointer habits, and runtime/editor coupling never accumulate.

## Day-1 project setup

1. **Split modules cleanly in `<Project>.uproject` and `Source/`:**
   - `<Game>` (`"Type": "Runtime"`): Shipping game code only.
   - `<Game>Editor` (`"Type": "Editor"`): Editor utilities, custom asset actions, and `UnrealEd` / `UMGEditor` / `Kismet` / `AssetTools` dependencies. Avoid pulling editor modules into the runtime `.Build.cs` via `if (Target.bBuildEditor)` unless an existing runtime class genuinely requires an editor hook.
   - `<Game>Tests` (`"Type": "DeveloperTool"` or `"Editor"`): Automation tests and smoke harnesses, keeping test code out of Shipping targets by structure rather than relying solely on `#if` guards.
2. **Pin modern UE5 build settings in both `.Target.cs` files:**
   - Set `DefaultBuildSettings = BuildSettingsVersion.Latest;` and `IncludeOrderVersion = EngineIncludeOrderVersion.Latest;` (enforces IWYU).
   - Enable `PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;` in every `.Build.cs`.
   - Enable the built-in `DataValidation` plugin in `<Project>.uproject` and add lightweight `UEditorValidatorBase` checks for asset prefixes, redirectors, and texture/mesh budgets.
3. **Commit formatting and static-analysis config before feature code:**
   - Add a UE-aware `.clang-format` (Microsoft/Allman style, `ColumnLimit: 120`, `SortIncludes: Never`, and `StatementMacros: [UCLASS, USTRUCT, UENUM, UINTERFACE, UFUNCTION, UPROPERTY, GENERATED_BODY]`).
   - Add `.editorconfig` (UTF-8, consistent indentation and line endings) and a changed-lines format check script pinned to one `clang-format` version.
   - Expose `-StaticAnalyzer=VisualCpp` (Windows) or `-StaticAnalyzer=Clang` in the project build script so Unreal Build Tool runs compiler static analysis over UE macros without extra setup. Optionally add `.clang-tidy` backed by UBT `-Mode=GenerateClangDatabase`. These build-wrapper checks were verified against Unreal Engine 5.9 UBT source on Windows (`UEBuildWindows.cs`, `VCToolChain.cs`, `TargetRules.cs`, `UEBuildTarget.cs`, and `UEBuildModuleCPP.cs`):
     - Any non-`None` `-StaticAnalyzer` sets `Target.bDisableLinking = true` and `Target.bIgnoreBuildOutputs = true`. Skip post-build executable checks, binary hashing, build-manifest writes, and packaging steps during static analysis. Otherwise a clean checkout fails after analysis, and a dirty checkout attributes the current commit to a stale executable.
     - `-StaticAnalyzer=Clang` clears `Target.bUseUnityBuild` with `report-in-main-source-file=true`, without clearing `Target.bForceUnityBuild`. Passing `-ForceUnity` with `-StaticAnalyzer=Clang` still compiles unity wrappers and suppresses project `.cpp` diagnostics without error. Reject combining `-ForceUnity` with `-StaticAnalyzer=Clang` in the build wrapper.
     - UBT sets `IntermediateEnvironment = Analyze` and appends `SA` to produce `<Target>SA` only on source-built engines. Installed Engine builds where `Engine/Build/InstalledBuild.txt` exists force `IntermediateEnvironment` back to `Default` and use `<Target>`. Check for `Engine/Build/InstalledBuild.txt` in any PCH-warming or intermediate-path helper.

## Authoring conventions

- **Naming & readability:** Use Epic prefixes (`A` Actor, `U` UObject, `F` struct/non-UObject class, `E` enum, `I` interface, `b` prefix for booleans like `bIsReady`). Never pack multiple statements onto one line; keep lines readable and diffable under the `.clang-format` column limit.
- **Primary header & unity hygiene:** Always include each `.cpp` file's matching primary `.h` first, include `#pragma once` in every header, and use uniquely named namespaces for file-local helpers so unity builds (`-ForceUnity -DisableAdaptiveUnity`) cannot collide.
- **Garbage collection & ownership:** Never store raw unprotected `UObject*` or `AActor*` pointers—or unguarded `TObjectPtr<T>` fields—on reflected classes. Use `UPROPERTY()` with `TObjectPtr<T>` for owning references, `TWeakObjectPtr<T>` for non-owning observers, and `TUniquePtr` / `TSharedPtr` for non-UObject C++ lifetimes.
- **Subsystem log categories:** Declare per-subsystem categories (`DECLARE_LOG_CATEGORY_EXTERN(LogMyGameCombat, Log, All);`) instead of `UE_LOG(LogTemp, ...)`, so logs can be filtered by subsystem during playtests and tuned for Shipping.
- **Recoverable vs. invariant assertions:** Reserve `check()`/`checkf()` for true programming invariants (such as thread affinity or non-zero divisors). For dynamic asset loads, external files, or network/save data, use `ensure()`/`ensureMsgf()` with a safe runtime fallback—`check()` is stripped under `DO_CHECK=0` in Shipping and turns a missing asset into a null dereference.
- **Asset references:** Prefer `UPrimaryDataAsset` or `UDeveloperSettings` holding `TSoftObjectPtr<T>` / `TSoftClassPtr<T>` loaded via `FStreamableManager` over hardcoded `TEXT("/Game/...")` string literals passed to `LoadObject`. String paths silently break when assets move or rename and bypass Unreal Redirectors.
- **Content naming (`ue5.style`):** Prefix authored assets consistently (`BP_`, `DA_`, `M_`, `MI_`, `SM_`, `SK_`, `T_`, `WBP_`, `AS_`, `BS_`, `NS_`), avoid spaces or special characters in `Content/` paths, and keep `Content/Developers/` out of committed/shipped content.

## Load and frame cost

For loading, frame-time, and memory practices, use [Unreal speed pass](../unreal-speed-pass/SKILL.md).

## Audit an existing project

Run the bundled read-only scanner ([audit_unreal_cpp.py](scripts/audit_unreal_cpp.py)) from this skill directory against any Unreal project root:

```bash
python <skill-dir>/scripts/audit_unreal_cpp.py /path/to/UnrealProject [--check-format] [--fail-on-critical]
```

It reports `.uproject` module layout, `.Target.cs` settings, `bBuildEditor` branches on runtime modules, headers missing `#pragma once`, unguarded `UObject*`/`AActor*`/`TObjectPtr<T>` member fields inside `UCLASS` bodies, `LogTemp` counts, runtime `check()` calls, hardcoded `/Game/` string paths, `LoadObject`/`LoadClass` calls, non-`b`-prefixed header booleans, overlong lines (`>140` chars), and largest files. Pass `--check-format` to also measure `.clang-format` drift across `Source/`.

The load-time hotspot counts are advisory. They report file loads near JSON parsing, `FImageUtils` image decodes, and `LoadObject`/`StaticLoadObject` in braced and simple unbraced loop bodies. Nearby calls can use different data, and the scanner can miss nested control flow in an unbraced loop. Check data flow at the reported lines and confirm the cost with a trace. A repeated load of an already loaded asset can be cheap.

## Review and handoff

1. Run `python <skill-dir>/scripts/audit_unreal_cpp.py /path/to/UnrealProject --fail-on-critical` (add `--check-format` when `clang-format` is installed) and fix newly introduced regressions before merging.
2. Verify changed lines pass the repository `clang-format` check, link a build with `-ForceUnity`, and run a separate `-StaticAnalyzer=VisualCpp` or `-StaticAnalyzer=Clang` pass without `-ForceUnity` on substantial C++ changes.
3. Before release or milestone packaging, run the companion [Unreal shipping readiness](../unreal-shipping-readiness/SKILL.md) audit.
