# Unreal display settings

Checked against the Unreal Engine 5.9 source on Windows. Confirm names and behavior again after an engine upgrade.

## Settings

- Use `UGameUserSettings` for mode, size and saving. Subclass it for the game's own options, and set the subclass as `GameUserSettingsClassName`.
- `EWindowMode` has `Fullscreen`, `WindowedFullscreen` (borderless) and `Windowed`.
- Set the choice with `SetFullscreenMode` and `SetScreenResolution`, then call `ApplyResolutionSettings(false)` to try it. `ApplySettings` also saves, so leave it until the player keeps the change.
- Hold the mode and size the player kept in your subclass. On keep, copy the tried values there, then call `ConfirmVideoMode` and `SaveSettings`. On going back, set the mode and size from the kept values and call `ApplyResolutionSettings(false)`. `RevertVideoMode` can bring back a snapped size, because the engine confirms those by itself.
- `UGameEngine::PreExit` calls `SaveSettings` on every normal exit. Override `SaveSettings` in the subclass so it writes the kept mode and size, then puts the tried ones back in memory. Without this, quitting during the countdown saves the mode still being tried.
- For `Fullscreen` and `WindowedFullscreen`, set the size to `GetDesktopResolution()`.
- Turn off `bAltEnterTogglesFullscreen` and `bF11TogglesFullscreen` in the input settings, and send your own shortcut through the page's setting.
- Command-line sizes such as `-ResX` can override saved ones. Test saved settings from a launch without them.

## Window sizes

`UKismetSystemLibrary::GetConvenientWindowedResolutions` mixes 16:9, 16:10 and 4:3, and scales the primary display's full size without taking off the taskbar. For a locked shape, build the list yourself from the work area in `FDisplayMetrics`, less the window's frame.

## Shape

- `bShouldWindowPreserveAspectRatio` in `GeneralProjectSettings` is on by default. It holds the shape while an edge is dragged. A snap or maximize isn't a drag, so it goes around the rule.
- `UGameEngine::OnViewportResized` writes every new windowed size into the settings and confirms it, snapped sizes included. The next `SaveSettings` would store it, which is the other reason to write only the kept size.
- The held shape is whatever size the program last gave the window, so a saved size in the wrong shape locks the wrong shape. Correct it before the window opens.
- The first window's size and mode come from `PreloadResolutionSettings`, which reads the saved file before your subclass exists. Override `LoadSettings` to check the loaded values. If they need correcting, change them, then call `RequestResolutionChange` and `IConsoleManager::Get().CallAllConsoleVariableSinks()`, so the window is created at the right size. With no saved file the engine starts in `WindowedFullscreen`.
- `MinWindowWidth` and `MinWindowHeight` default to 640 and 480. Set both from the smallest supported size, and no larger than the window you offer on the smallest monitor.
- Turn on `bConstrainAspectRatio` and set `AspectRatio` on every game camera, from one shared default. The engine then keeps the picture whole and draws black bars. Set `bDefaultConstrainAspectRatio` and `DefaultAspectRatio` on the player camera manager too, or a menu level with no camera fills the window without bars.
- Add the interface with `AddToPlayerScreen`, which lays it out inside that same picture. `AddToViewport` fills the whole window, bars included, so keep it for full-window fades.

## Focus

- `UUserWidget` passes clicks through its empty areas by default. Make a full-screen page `Visible` so it catches them.
- With UI-only input, a click that reaches the game viewport leaves the viewport holding focus and the page getting no keys. If the page also pauses the game, nothing can move on. When the viewport has focus while a page is open, give focus back to the page.

## Checks

Editor windows don't show how the game's own window behaves. Launch with `-game` or use a packaged build for mode, drag, snap and restart checks.
