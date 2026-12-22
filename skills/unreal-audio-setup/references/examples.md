# Example applications

These two tabletop fixtures use fictional project inputs to illustrate greenfield and retrofit audio setups.

## New project · Tidewatch

**Inputs.** A new Unreal Engine 5.8 coastal stealth game needs exploration and alert music with smooth bar-synced intensity changes, a continuous rain ambience bed, dialogue ducking, and a pause menu that muffles music and ambience.

**Walkthrough.** Follow the **New project** path:
1. Author `SC_Master` / `SMX_Master` and child buses `Music`, `Ambience`, `SFX`, `UI`, and `Voice`; wire defaults in `Config/DefaultEngine.ini` and enable `PlayWhenSilent` on looping music and rain assets.
2. Enable `AudioModulation` (alongside the built-in `Metasound` plugin and `AudioMixer` Quartz clock). Drive user sliders and dialogue ducking via `USoundSubmix` volume modulation and pause muffling via `USoundClass` `LowpassModulationDestination` through `CB_*` / `CBM_*` Control Bus Mixes—leaving component volumes untouched to avoid double attenuation.
3. Author a MetaSound Source (`MS_BayExploration`) exposing `Intensity` and `PauseMuffle` inputs, quantized via Quartz for alert-state switches, and register all cues in `DA_AudioManifest` (`FGameplayTag` -> `TSoftObjectPtr<USoundBase>`).
4. Put zone/alert/overlay resolution in a pure presentation Music Director backed by a narrow transport interface. Run headless director tests for alert escalation, pause muffle, and unmute recovery, then confirm live transitions and sliders in PIE.

## Retrofit · Clockwork Arena

**Inputs.** An existing Unreal 5.8 arena game ported from another engine plays `.wav` files via `UGameplayStatics::CreateSound2D` and a JSON cue map. Tracks cut abruptly on screen transitions, pause menus leave music full-volume, and user sliders multiply directly onto component volumes.

**Walkthrough.** Follow the **Existing project** path and [retrofit bridges](retrofit-bridges.md):
1. Introduce a pure presentation Music Director and `IMusicTransport` interface so screens push declarative state (zone, overlays, combat events) instead of calling `PlayMusic` directly.
2. Add a dynamic root submix bridge (`Master -> Music, Ambience, SFX, UI`) connected per `AudioDeviceId`, moving user sliders and combat ducking onto the submix layer while reserving component `VolumeMultiplier` strictly for equal-power `sin`/`cos` crossfade envelopes.
3. Add smoothed pause/settings low-pass filtering across active and fading music voices, plus `ApplyAdaptiveParameters` and `RequestAmbienceBed` hooks on the transport for a later MetaSounds upgrade.
4. Verify director state transitions headlessly, verify zero double-attenuation and smooth crossfades in PIE, and keep existing JSON cues working throughout the migration.
