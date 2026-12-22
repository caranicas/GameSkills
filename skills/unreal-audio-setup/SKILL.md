---
name: unreal-audio-setup
description: Set up an Unreal Engine 5.8 audio mix graph, adaptive music architecture, and data-driven cue manifest, or retrofit a legacy playback pipeline onto Unreal audio systems. Use when bootstrapping game audio, designing Sound Classes, Submixes, Audio Modulation, MetaSounds or Quartz routing, or replacing ad-hoc CreateSound2D playback.
---

# Unreal audio setup

Build on Unreal Engine 5.8's native audio stack: authored `USoundClass` and `USoundSubmix` assets, `AudioModulation`, `MetaSounds`, and `Quartz` (plus `Harmonix` when bar/beat-locked gameplay or MIDI sync is required). Reach for external middleware (Wwise or FMOD) only when a sound team explicitly requires its authoring suite or cross-engine parity.

## New project

1. **Author the bus hierarchy as real assets.** Create a `USoundClass` and `USoundSubmix` hierarchy (`Master` -> `Music`, `Ambience`, `SFX`, `UI`, `Voice`) using non-colliding prefixes (`SC_`, `SMX_`—avoiding `SM_`, which belongs to Static Meshes) and wire the defaults in `Config/DefaultEngine.ini`. Set `EVirtualizationMode::PlayWhenSilent` on looping music and ambience so muting or ducking preserves timeline continuity instead of restarting tracks.
2. **Drive sliders, ducking, and overlay filtering with Audio Modulation.** Enable the `AudioModulation` plugin. Bind `USoundControlBus` (`CB_`) and `USoundControlBusMix` (`CBM_`) assets to `USoundSubmix` volume modulation (user volume/mute sliders from `UGameUserSettings`, plus combat or dialogue ducking) and to `USoundClass` low-pass modulation (`LowpassModulationDestination` on `SC_Music` / `SC_Ambience`) for pause/settings muffling—or update a `USubmixEffectFilterPreset` on `SMX_Music` / `SMX_Ambience` imperatively (or via submix Wet/Dry modulation). Enforce **single-source attenuation**: master and bus gains live on the mix/submix graph, never multiplied a second time on individual `UAudioComponent`s.
3. **Author adaptive music in MetaSounds and quantize with Quartz.** Use `MetaSounds` (`MS_`) for multi-stem adaptive loops and procedural SFX variations, exposing clean named float and trigger inputs (such as intensity, focus, section trigger, and pause muffle). Use `Quartz` (or `Harmonix` where musical grid sync is central) for quantized section switches and stinger-to-loop handoffs.
4. **Keep cues data-driven in a manifest.** Map semantic cue IDs (`FGameplayTag` or typed keys) to `TSoftObjectPtr<USoundBase>` in a `UPrimaryDataAsset` (`DA_`) or `UDeveloperSettings` registry, alongside bus classification, base gain, and crossfade policy. Avoid hardcoded `TEXT("/Game/...")` `LoadObject` calls and validate cue references with `DataValidation` or an automation test.
5. **Separate a pure presentation director from the audio transport.** Keep a presentation-owned Audio/Music Director that resolves the active cue, ambience bed, ducking/muffle targets, and adaptive parameters solely from committed presentation state (route, zone, modal overlays, gameplay dynamics)—never mutating simulation rules. Push outputs through a narrow transport interface so the director is deterministically unit-testable headless without an audio device and stays swappable as static loops upgrade to MetaSounds.

## Existing project

When retrofitting a legacy `CreateSound2D` or JSON playback pipeline without breaking live cues, introduce the pure director and transport seam first, then apply the [retrofit bridges](references/retrofit-bridges.md) to attach a submix graph, eliminate double attenuation, add equal-power crossfades and overlay low-pass filtering, and reserve clean MetaSounds and ambience hooks for later milestones.

## Verify the handoff

1. **Headless director tests.** Verify route/zone cue resolution, overlay muffle state, ducking attack/hold/release envelopes, stinger preservation, unmute recovery, and missing-cue fallback without an audio device.
2. **Single-source attenuation and mute check.** In Play in Editor (or an audio smoke run), verify each slider affects only its own bus, muting and unmuting music restores the active zone track cleanly, and no bus is attenuated twice.
3. **Transitions and overlays in Play.** Exercise zone transitions, stinger-to-loop handoffs, and pause/settings overlays; confirm smooth equal-power or quantized fades with no clicks, leaked voices, or stuck low-pass filters.
4. **Asset and cook check.** Verify all manifest cues resolve, follow project asset prefixes, and cook cleanly under `Shipping` (paired with BrainFactory's `unreal-shipping-readiness` audit when available).

Use the [example applications](references/examples.md) to check both greenfield and retrofit workflows.
