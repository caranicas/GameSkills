---
name: unreal-speed-pass
description: Speed up an Unreal game's screen loading, frame time or memory while keeping its visuals and behavior unchanged. Use when a screen, match or menu is slow to open, hitches, or uses more memory than it should, and the goal is the same result for less cost.
---

# Unreal speed pass

A speed pass changes how the game reaches a result, not the result. Measure first, change one cause at a time, and prove both the gain and the unchanged picture on the same route. Use the [performance comparison review](../game-playtest-audits/references/performance-comparison.md) before handing off.

## Measure before changing

1. Pick the routes players wait on: boot, each screen entry, match start, and any repeatable busy state. Follow the project's normal launch route in the Editor's `-game` or Play mode.
2. Add development-only timing scopes at each screen entry and major build step. Each scope writes one greppable log line with its name, elapsed milliseconds and memory delta, and opens an Insights CPU scope (`TRACE_CPUPROFILER_EVENT_SCOPE` or a CSV timing stat). Compile the helper out of `Shipping` with `#if !UE_BUILD_SHIPPING` so it costs nothing in release.
3. Run the route and read the slowest scopes and the largest memory deltas first. Look for the same work repeated: the same document parsed per item, the same catalog loaded by several screens, or a view rebuilt every frame with unchanged inputs. Record traces with the [trace capture commands](references/trace-capture.md) when the log lines do not explain the cost.

For example, in Fractured Consciousness the scopes showed one study screen rebuilding the same 3D documents for each of 29 figures (1.7 s, +497 MB) and two screens loading one immutable catalog separately.

## Remove repeated work

Prefer fixes that keep every pixel and rule identical:

- **Parse immutable data once.** Load a data document once per session and share it read-only. In development builds, invalidate it when the source file's timestamp changes so live edits still appear.
- **Keep session-wide data in one owner.** Hold immutable presentation data that several screens use on the GameInstance or a `UGameInstanceSubsystem`, not on each screen.
- **Rebuild only on change.** Gate per-frame view rebuilds on a cheap integer key, such as a revision or generation counter bumped when the model changes. Leave controls that genuinely depend on time or poll a service on the per-frame path.
- **Compute a frame's layout once.** When several paint callbacks ask for the same layout result, cache it for the current frame.

Keep each fix in its own commit with its scope numbers so a regression can be traced to one change.

## Textures and images

- Atlas small repeated UI pieces, such as glyphs, icons and frame corners, so one texture serves many draws.
- Keep large illustrations, such as card faces, as individual cooked textures with mips. Atlasing them defeats per-texture streaming and mip selection, bleeds neighbors at lower mips and keeps a whole sheet resident to show one card.
- Measure runtime PNG decode into transient textures before changing it. It costs CPU at screen entry and 4 bytes per pixel without mips. First consider moving the decode off the game thread, which needs no asset change. Convert to cooked assets when a packaged measurement shows the decode cost is material.
- Before converting, find code that reads texture pixels on the CPU, such as composition or background decode. A packaged build cannot read cooked, compressed platform data that way, so those consumers need their own path.

## Load-time claims

Editor `-game` load timings do not predict cooked builds. Uncooked package reads and synchronous `LoadObject` calls can dominate the Editor number, and a cooked build can differ substantially. Use Editor timings to compare before and after on the same machine, and measure the package before deciding a load-time fix. A claim about packaged load time needs a Development package, built only when the project's release rules allow it.

## Verify the handoff

1. Run the [performance comparison](../game-playtest-audits/references/performance-comparison.md): interleaved before/after runs, medians per scope, and a visual parity check against same-build noise.
2. Run the project's tests and Shipping compile gate so the timing helper and caches build out cleanly.
3. Report each fix with its before and after medians, the number of rounds, the launch mode and the parity result.
