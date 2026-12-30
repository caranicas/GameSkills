# Diagnose controller input

Use this when a physical controller does nothing, stops partway, or works in one place and not another. The [controller support](../../game-controller-support/SKILL.md) skill covers building it.

Follow the press along its path and find the last place it is seen. Change one thing at a time from there.

| Where to look | Quick check | If it fails here |
| --- | --- | --- |
| System | Open the operating system's controller test, or a tiny program that only prints readings. | Cable, pairing, driver, or another program holding the device |
| Window | Log when the window gains and loses focus. Click into the game once, then press again. | Another window is in front, or a launcher kept focus |
| Engine | Log the first raw button and stick reading in the session. | Plugin, unsupported device, or a device that has stopped sending |
| Binding | Log which mapping contexts are live when the press arrives. | The wrong context, or a screen that takes the press first |
| Screen | Log which widget has focus and what it did. | No focus, or a disabled control |
| Action | Log refusals with a reason: no target, no room, not enough to spend, locked. | The rule is working, and the player needs a clearer answer |

## Tell apart two common failures

**It never worked in this session.** Suspect focus, the plugin or the device. A process that starts behind another window may see no readings at all.

**It worked, then stopped.** Note how many seconds passed and which screen was up. Then compare:

1. The same screen with vibration turned off.
2. The same screen with the frame rate limited to 60.
3. A fresh start of the game, without reconnecting the controller.

If either of the first two keeps it alive, and only a restart brings it back, count vibration messages a second. Limit them in the shared owner and repeat the original route without the frame limit, for longer than it took to fail.

## What counts as evidence

- A person pressing a physical controller, with the log showing the press arrive, supports "the controller works".
- Injected key events support bindings, focus and navigation only. Say so in the report.
- A passing run of a few seconds doesn't cover a failure that builds up. State how long each run lasted.
- Record the controller model, wired or wireless, and the frame rate on the screen tested.

For missed presses during transitions, use the [input gaps audit](audits.md#focused-playtest-audit-procedures).
