# Retrofit bridges for legacy Unreal audio

Use these patterns when an existing Unreal project already plays cues through `UGameplayStatics::CreateSound2D`, raw `USoundWave` pointers, or a legacy JSON manifest and you need UE 5.8 mix routing, crossfades, and adaptive seams without breaking existing callers.

## Attach a dynamic submix graph safely

When authored `USoundClass` / `USoundSubmix` assets cannot replace every cue immediately:

- Subclass `USoundSubmix` with `bIsDynamic = 1` and `bAutoDisable = false` for the runtime root submix so it can connect cleanly to the active `AudioDevice`'s main submix via `DynamicConnect(AudioDeviceHandle, &MainSubmix)`.
- Track the connected `Audio::FDeviceId`; reconnect if the world or audio device changes, and `DynamicDisconnect` plus unregister transient `USoundClass`es from `FAudioDeviceManager` on teardown.
- Classify every playback path onto a single bus (`Master -> Music, Ambience, SFX, UI, Voice`) from manifest metadata with a deterministic path fallback, and assign `SoundClassOverride` on spawned `UAudioComponent`s.

## Prevent double attenuation

- Once the submix graph is connected, push user volume/mute sliders and dynamic ducking exclusively to the submix or `AudioModulation` layer.
- Keep each `UAudioComponent`'s `VolumeMultiplier` strictly for its per-voice fade envelope (startup fade-in, crossfade, or fade-out).
- Retain component-level gain math only as a defensive fallback when no audio device or submix graph is connected (such as headless runs).

## Equal-power crossfades and stinger handoffs

- Use equal-power curves—`sin(t * pi/2)` fade-in and `cos(t * pi/2)` fade-out—across overlapping active and fading-out `UAudioComponent` voices so transitions never dip audibly in the middle.
- Preserve non-looping reveal or phase stingers against incidental route refreshes, and shorten the follow-up loop fade-in when handing off directly after a completed stinger.
- Apply pause/settings low-pass filtering consistently to both active music voices and any fading-out tails (until replaced by `USoundClass` low-pass modulation on `SC_Music` or a `USubmixEffectFilterPreset` on `SMX_Music`).

## Reserve forward-compatible seams

- Expose `ApplyAdaptiveParameters(...)` and `RequestAmbienceBed(...)` on the transport interface from the start of the retrofit—even if the initial implementation caches them—so callers never change when static `USoundWave` loops upgrade to `MetaSounds` or dedicated ambience beds.
- Add a `SetSuspended(bool)` gate on the Music Director so exclusive diagnostics (such as `-audio-smoke`) can trigger cues directly without the director fighting them.
