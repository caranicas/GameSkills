# Trace capture commands

Use these when the timing log lines do not explain a cost. The capture and export switches were checked against Unreal Engine 5.9 source in `TraceAuxiliary.cpp`, `CsvProfiler.cpp`, `ExportCommandsTests.cpp`, and `TimingProfilerManager.cpp`.

## Record a trace

Launch the game with `-trace=cpu,frame -tracefile=<path>.utrace`. Development timing scopes made with `TRACE_CPUPROFILER_EVENT_SCOPE` appear as CPU timers.

CSV timing stats such as `CSV_SCOPED_TIMING_STAT_EXCLUSIVE` reach Insights only while a CSV capture is running and the matching named-event switch is set:

- `-csvNamedEvents` emits exclusive stats; `-csvNamedEventsTiming` emits normal timing stats.
- `-csvCaptureFrames=<large number>` starts a capture at boot.
- `-csvStartOnEvent=<name>` with `-csvCaptureOnEventFrameCount=<n>` starts a capture when the game emits that CSV event.

Let the capture finish and check for a finalized CSV before ending the process.

## Export timer statistics headlessly

```
UnrealInsights.exe -OpenTraceFile="<trace>" -ABSLOG="<log>" -AutoQuit -NoUI -ExecOnAnalysisCompleteCmd="TimingInsights.ExportTimerStatistics <out.csv> -threads=GameThread" -log
```

Pass this as one command string with quotes only around the values, as above. If a process library wraps the whole `-ExecOnAnalysisCompleteCmd=...` argument in quotes, Insights opens and quits without exporting. Check that the CSV exists after each run rather than trusting the exit code.

`-threads=` takes a comma-separated list with wildcards, for example `-threads=GameThread,Render*`.
