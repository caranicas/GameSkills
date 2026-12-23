# Performance comparison

Use this to check a claimed gain in load time, frame time or memory, and that the change kept visuals and behavior the same. Engine skills such as the [Unreal speed pass](../../unreal-speed-pass/SKILL.md) cover how to make and instrument the change.

## Compare before and after

1. Build both versions once and keep each build separate. Before every run, confirm which build is running, for example from a revision written to the log, so a stale build cannot stand in for the other. Record both revisions and how the game was launched.
2. Use the same machine, route, settings and save state for every run. Decide whether you are measuring a cold start or a warm run, and keep that the same for both builds.
3. Alternate the builds: before, after, before, after. Use at least three pairs. Background work such as compiles, downloads or other processes can change timings by a lot, and alternating spreads that noise across both builds.
4. Report the median for each measured step and the number of pairs. If both runs in a pair are slower than the other pairs on every step, including steps the change didn't touch, treat that pair as machine noise. Rerun it once and report the discarded pair.
5. For frame time, report the median and a high percentile, such as the 95th or 99th, and list spikes separately. An average can be dominated by a few setup frames.
6. For memory, sample the same measure, such as peak or resident memory, at the same points on the route in both builds. Report its median per point and say whether it is an absolute value or a change from the previous point.

A measurement in the editor or a development launch supports a before-and-after comparison on the same setup. A claim about shipped load time or frame rate needs a measurement on a packaged build on the target hardware, made under the project's release rules.

## Check visual parity

1. Capture matched frames from both builds at the same points on the route, with the same viewport and settings.
2. First capture the same build twice and measure how much those captures differ. That is the noise baseline.
3. Compare before against after, and judge differences against the baseline, not against zero.
4. Inspect each outlier at full resolution. A shrunken side-by-side can make identical images look different.
5. If a frame shows placeholder materials, missing textures or a shader-compile notice, the capture was taken before loading finished. Recapture before calling it a regression.

## Report

For each fix, give the measured step, the before and after medians for time and memory, the number of pairs, the launch mode and any rerun pairs with the reason. Give the parity baseline, the compared frames and any outliers with their full-resolution verdict. Keep timing, parity and behavior results separate.
