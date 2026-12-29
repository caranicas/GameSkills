---
name: game-controller-support
description: Add, extend or check controller support in a game. Use when mapping a gamepad, adding vibration, stick aiming, selection wheels or button prompts, handling hot-plugging and focus, or proving that a physical controller works. Covers general practice, with an Unreal reference.
---

# Game controller support

Settle who owns the controller before mapping buttons. One place reads the device, one place turns readings into game actions, and one place sends vibration. Screens and characters ask for actions and never touch the device.

Try each step with a physical controller as you build it. A test that injects key events starts after the driver, the operating system and window focus, so it passes while the real controller does nothing.

## Set up the input

1. **Name actions by what the player does.** Give each action one typed identity, then bind buttons and keys to it. Let the screen or mode in front decide which actions are live.
2. **Write the whole layout on one page.** Put every button in a table with what it does in each mode: play, aiming, an open wheel, menus and a cutscene. Look for one button with two jobs in the same moment, and for actions the player needs together that share a thumb.
3. **Decide what each stick means while something is open.** When a wheel or menu takes a stick, stop that stick from moving the character or camera until it returns to rest.
4. **Shape the sticks once.** Apply the dead zone and response curve in the shared input layer. Pick a rest threshold a little above the drift of a worn stick, and a lower threshold for letting go than for pointing, so a choice doesn't flicker at the edge.
5. **Read a direction and its button from the same frame.** A button often arrives before the stick that says which way. For a directional dodge, use the stick's current reading when the button lands, and pick a sensible direction for a resting stick.
6. **Follow the last device used.** Switch button pictures when the player changes device, match the family of the connected controller, and ignore tiny stick movement so a controller on the desk doesn't take over from the mouse.
7. **Handle leaving and coming back.** Pause when a controller in use disconnects. Take it back when it returns, without a restart. Clear held buttons when the window loses focus, so nothing stays pressed.

## Send vibration sparingly

Vibration shares a connection with the readings. Too many vibration messages can delay the readings, or stop them until the game restarts, with no error in the log.

- Keep one owner that holds the wanted strength. Gameplay sets the strength, and only the owner talks to the device.
- Send a message when the strength changes, with a short minimum gap between messages. Repeat an unchanged strength slowly if the device needs a reminder to keep going.
- Send zero once when an effect ends, and again when the game pauses, loses focus, changes level or quits.
- Let effects blend by strongest value, and offer a strength setting that includes off.

Watch for engines that send vibration every frame. A menu with little to draw can run far faster than the game, so it can flood the device while every playable scene looks fine.

## Make choices on a stick

- Give a choice the same direction every time. Keep the layout steady as options are added inside a group.
- Offer both ways of confirming when players differ: let go to choose, or press again to choose. Ignore the sideways knock of pressing a stick in.
- Dim an option the player can't take and refuse it with a short sound. Keep the wheel open for another choice. Do the check in the same rule the action itself uses, so the picture and the result never disagree.
- Give an immediate answer to a press that can't work right now, such as an air move used on the ground. Silence reads as a missing feature or a broken button.
- Cancel closes the choice and keeps what the player had.

For example, [Wick](../../examples/wick/README.md) picks an oil from a wheel of four. The fourth isn't in the bag yet, so its petal is dim. Pointing there and confirming plays a soft knock, the wheel stays up and the lantern keeps the oil it had.

Menus also need a way in and a way back on the controller alone. Follow [give every screen a way back](../game-ui-review/SKILL.md#give-every-screen-a-way-back).

## Prove it with the real controller

Run this with a physical controller before calling support done, and repeat it after changing input, vibration, the main menu, windowing or the engine version.

1. Launch the way a player does, and start on the fastest screen, usually the main menu. Remove the frame limit if players can.
2. Without touching the mouse or keyboard, go from the menu into play, open every wheel and panel, pause, return to the menu and quit.
3. Stay on each kind of screen for at least half a minute with vibration on, moving a stick throughout. Failures from vibration can take several seconds to appear.
4. Switch to another window and back. Unplug the controller and reconnect it, then keep playing.
5. Repeat for each supported controller and connection, because wired and wireless can take different paths through the system.

Keep a short log on in development builds: when the window gains or loses focus, when a device connects, and the first real button and stick reading of each session. One line then tells a missing device apart from a missing binding.

Keep injected presses for regression tests of bindings, focus and menu routes. Add a check that counts vibration messages over a few seconds on the fastest screen, since that needs no hardware. Label both as simulated in the evidence.

When a controller stops responding, use the [controller diagnosis](../game-playtest-audits/references/controller-input.md). In Unreal, see [Unreal controller notes](references/unreal.md).
