---
name: game-display-settings
description: Add or check a game's screen settings, including full screen, borderless and windowed modes, window sizes and a locked aspect ratio such as 16:9. Use when creating a project's first menu, adding a display page, or when a window stretches, snaps to odd shapes, opens off screen or forgets its size. Covers general practice, with an Unreal reference.
---

# Game display settings

Make the screen setting the first setting in the first menu. Every later screen is laid out inside the shape it guarantees, and every playtest starts with choosing a window.

## Decide the shape first

Write these down with the project's other foundations:

- **The supported shape.** Pick one aspect ratio, such as 16:9, or a range the camera and interface are both designed for.
- **What fills the rest.** When the screen or window has another shape, keep the picture whole and centered with plain bars. Stretching distorts it, and filling can crop the interface.
- **The smallest size.** Use the smallest one where the interface still reads, and design against it. It has to fit the smallest monitor you support, so the window's lower limit never pushes it past the edge.
- **The first start.** Choose which mode a new player gets. Borderless on their own monitor is a safe default.

Give one component the job of working out the picture area. The camera, interface, pointer positions and screenshots all use that area. If each works it out alone, the interface drifts into the bars.

## Build the page

1. **Mode.** Offer full screen, borderless and windowed. If the platform or engine treats two of them the same, offer the ones that differ.
2. **Size.** In windowed mode, list the sizes in the supported shape that fit the current monitor, with its taskbar and the window's own frame taken off. Build the list from the monitor each time the page opens. In full screen and borderless, use the monitor's own size and show the row as fixed. A window size left over from before must not become the full screen size.
3. **Apply.** Change the mode and size together, once the player confirms. Browsing the list shouldn't resize the window under the pointer.
4. **Keep or go back.** After a change to full screen, ask whether to keep it and go back by itself after a short countdown. Start focus on going back. A player who sees nothing gets their screen back by waiting.
5. **Save.** Store the mode, size and monitor when the player keeps them, and only those. A change still being tried stays out of the saved file, even if the player quits during the countdown. On the next start, check them against the monitors present and use the largest size that fits when the saved one doesn't.

For 16:9, start from this list and drop what doesn't fit: 1280×720, 1600×900, 1760×990, 1920×1080, 2240×1260, 2560×1440, 3200×1800 and 3840×2160. A 1920×1080 window doesn't fit a 1920×1080 monitor once its frame and the taskbar are counted, so the largest window there is 1760×990 or 1600×900, depending on how tall those are. If nothing on the list fits, as on a 1366×768 laptop, offer borderless and one window at the largest supported shape that fits.

Follow [give every screen a way back](../game-ui-review/SKILL.md#give-every-screen-a-way-back) for the page, and reach it from both the main menu and pause. Give full screen a shortcut that uses the same setting, so the page always shows the real state. Turn off any full screen shortcut the engine brings along, because it changes and saves the mode without the page.

## Hold the shape in a window

The player can change a window in several ways, and each one arrives differently:

- **Dragging an edge.** Keep the shape while the window follows the pointer.
- **Snapping and maximizing.** The system picks the size and can skip the drag rule. Let it, and show bars. Resizing the window back fights the player's window manager.
- **Moving to another monitor.** Check the size against the new monitor and its scaling.

Treat a dragged size as temporary, and save it only if it has the supported shape. Otherwise the next start opens in the odd shape and may lock to it.

For example, [Wick](../../examples/wick/README.md)'s lane is framed for 16:9. Snapped to half of a 2560×1440 monitor, the window is 1280×1440 and the picture is 1280×720 in the middle. The ridge lamps stay round, and the oil count stays in the picture's corner.

## Keep input through window changes

Changing mode, clicking away and coming back can all move focus off the open screen. A paused screen that loses focus takes no input at all, and the player is stuck.

- Have the open screen own focus. When the window returns or the mode changes, give focus back to the control that had it.
- Make a click anywhere on an open screen stay with that screen. An empty part shouldn't pass the click to the game behind it.
- Clear held buttons when the window loses focus.

## Verify the handoff

Run these on the real window, once with the mouse and once with each other supported device:

1. Delete the saved settings and start. The game opens in the first-start mode you chose. A window has the supported shape and fits the monitor, and borderless shows bars where the monitor has another shape.
2. Apply every mode and size. Start again after each mode and check that it returns.
3. Change to full screen and wait. It goes back without a press, to the size the player had kept. Try it again and quit during the countdown. The next start uses the earlier mode.
4. Drag a corner and an edge, snap to each side, and maximize. A circle on screen stays round and nothing sits in the bars.
5. With a menu open, and again with a dialogue open, click its empty areas, switch to another window and click back in. The next press works.
6. Save a size larger than the monitor and start. The window still fits.
7. Read the interface at the smallest size.

Repeat on a monitor of another shape, such as an ultrawide, or force such a window and label it as simulated. Keep the size list as an automated test, since it needs only a monitor size as input.

In Unreal, see [Unreal display settings](references/unreal.md).
