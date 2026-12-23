---
name: unreal-speed-pass
description: Speed up an Unreal game's screen loading, frame time or memory while keeping its visuals and behavior unchanged. Use when a screen, match or menu is slow to open, hitches, or uses more memory than it should, and the goal is the same result for less cost.
---

# Unreal speed pass

A speed pass changes how the game reaches a result, not the result. Measure first, change one cause at a time, and prove both the gain and the unchanged picture on the same route. Use the [performance comparison review](../game-playtest-audits/references/performance-comparison.md) before handing off.

## Measure before changing

1. Pick the routes players wait on: boot, each screen entry, match start, and any repeatable busy state. Follow the project's normal launch route in the Editor's `-game` or Play mode.
2. Add development-only timing scopes at each screen entry and major build step. Each scope writes one greppable log line with its name, elapsed milliseconds and memory delta, and opens an Insights CPU scope with `TRACE_CPUPROFILER_EVENT_SCOPE`. A CSV timing stat also works, but it reaches Insights only with the capture flags in [trace capture](references/trace-capture.md). Compile the helper out of `Shipping` with `#if !UE_BUILD_SHIPPING` so it costs nothing in release.
3. Run the route and read the slowest scopes and the largest memory deltas first. Look for the same work repeated: the same document parsed per item, the same catalog loaded by several screens, or a view rebuilt every frame with unchanged inputs. Record traces with the [trace capture commands](references/trace-capture.md) when the log lines do not explain the cost. To find advisory load-time candidates in runtime source before tracing, run the [Unreal C++ audit](../unreal-cpp-standards/SKILL.md#audit-an-existing-project) and confirm any reported line with a measurement.

For example, the scopes might show an inventory screen parsing the same item file once for every slot it fills, or two menus each loading their own copy of one unchanging catalog.

## Remove repeated work

Prefer fixes that keep every pixel and rule identical:

- **Parse immutable data once.** Load a data document once per session and share it read-only. In development builds, invalidate it when the source file's timestamp changes so live edits still appear.
- **Keep session-wide data in one owner.** Hold immutable presentation data that several screens use on the GameInstance or a `UGameInstanceSubsystem`, not on each screen.
- **Rebuild only on change.** Gate per-frame view rebuilds on a cheap integer key, such as a revision or generation counter bumped when the model changes. Leave controls that genuinely depend on time or poll a service on the per-frame path.
- **Compute a frame's layout once.** When several paint callbacks ask for the same layout result, cache it for the current frame.

Keep each fix in its own commit with its scope numbers so a regression can be traced to one change.

## Textures and images

- Atlas small repeated UI pieces, such as glyphs, icons and frame corners, so one texture serves many draws.
- Keep large illustrations, such as portraits or full-screen art, as individual cooked textures with mips. Atlasing them defeats per-texture streaming and mip selection, bleeds neighbors at lower mips and keeps a whole sheet resident to show one image.
- Measure runtime PNG/JPG decode into transient textures (search for `FImageUtils::DecompressImage`, `FImageUtils::ImportBufferAsTexture2D`, and `FImageUtils::ImportFileAsTexture2D`) before changing it. It costs CPU at screen entry and 4 bytes per pixel without mips. First consider moving the decode off the game thread, which needs no asset change. Convert to cooked assets when a packaged measurement shows the decode cost is material.
- Before converting, find code that reads texture pixels on the CPU, such as composition or background decode. A packaged build cannot read cooked, compressed platform data that way, so those consumers need their own path.

## Load-time claims

Editor `-game` load timings do not predict cooked builds. Uncooked package reads and synchronous `LoadObject` calls can dominate the Editor number, and a cooked build can differ substantially. Measure a Development package before deciding a load-time fix. The [performance comparison](../game-playtest-audits/references/performance-comparison.md) says what each kind of measurement supports.

## Verify the handoff

1. Run the [performance comparison](../game-playtest-audits/references/performance-comparison.md).
2. Run the project's tests and Shipping compile gate so the timing helper and caches build out cleanly.
3. Report each fix as its [Report](../game-playtest-audits/references/performance-comparison.md#report) section describes.
