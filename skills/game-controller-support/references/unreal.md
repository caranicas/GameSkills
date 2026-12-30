# Unreal controller notes

Set up mapping contexts and screen navigation with the [UI and input shell](../../unreal-project-setup/references/ui-and-input-shell.md). These notes cover the device itself.

## Vibration

`APlayerController` works out force feedback every tick and passes it to the input device, even when nothing has changed. On an unlimited frame rate that can mean several hundred messages a second.

- Give every PlayerController in the game one shared base class, including the menu's. Override `UpdateForceFeedback` there, and pass values on only when they change, no more often than a short fixed gap, with a slow repeat.
- Count what is passed on, so an automated test can stand on the main menu for a few seconds and check the total.
- Keep playing effects through `ClientPlayForceFeedback` and force feedback assets, so gameplay code doesn't need to know about the limit.

## Readings and focus

- Check which plugin supplies the controller in this project, such as XInput or Game Input. They support different devices, and enabling two can report each press twice.
- On Windows, a controller plugin may deliver readings only while the game's window is in front. Bring the window forward before testing, and log `FSlateApplication`'s activation changes.
- To log the first real press, register an `IInputProcessor` and note the first key event and the first stick event past its dead zone. Leave the event unhandled.
- Menu focus needs a focused widget. Set it when the screen opens, and again when the game regains focus.

## Slow motion

Read sticks and time wheel animations with real time. Global time dilation slows actor ticks, so a wheel that opens in slow motion feels stuck if its own timing slows too. When several features slow time, give one function the job of choosing the rate, so closing a wheel doesn't cancel another effect.
