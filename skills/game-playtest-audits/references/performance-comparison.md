# Performance comparison

Use this to check a claimed speed, frame-time or memory gain, and that the change kept visuals and behavior the same. The [Unreal speed pass](../../unreal-speed-pass/SKILL.md) covers how to make the change.

## Compare before and after

1. Build both revisions once. Save each build's binaries as a set, then mirror one set into the project's binaries folder before each run. Confirm which set is in place, for example from a logged revision, so a stale copy cannot pass as the other build. Record both revisions and the launch mode.
2. Alternate before and after within each round, for at least three rounds, on the same route, profile and settings. Background compiles or other workspaces can make sequential sweeps vary widely; in one project the same route took 135 to 269 seconds. Interleaving keeps that noise equal on both sides.
3. Report the median per scope, with the round count. When every scope in a run is slower, including untouched ones, treat it as contention and rerun that round rather than reporting a regression.
4. Report per-frame cost as a median, with spikes listed separately. An average can be dominated by a few setup frames: one desk paint averaged 12 to 15 ms while its median was 0.005 ms.

Editor timings support before/after comparisons only. A packaged load-time claim needs a Development package built under the project's release rules. In one Editor run, battle start was dominated by 509 synchronous `LoadObject` calls spending 3.0 s on uncooked package summaries and 1.9 s on skeletal mesh serialization. A cooked build can differ substantially, so measure the package before deciding a load-time fix.

## Check visual parity

1. Capture matched frames on both builds at the same route points, viewport and settings.
2. Capture the same build twice first and measure the difference between those runs. That is the noise baseline.
3. Compare before against after, and judge differences against the baseline, not against zero.
4. Inspect each outlier at full resolution. A shrunken side-by-side montage can make identical rows look different.
5. A frame with grey default materials or a "Preparing Shaders" notice means shader compilation was still running at capture. Rerun and recapture before calling it a regression.

## Report

For each fix, give the scope, before and after medians, rounds, launch mode, and any rerun rounds with the reason. Give the parity baseline, the compared frames and any outliers with their full-resolution verdict. Keep timing, parity and behavior results separate.
