# UI and input shell

Set up input routing and screen navigation once at the foundation layer so individual screens never fight over focus, Back buttons, or raw key polls.

## Enhanced Input baseline

- Enable `EnhancedInput` and author `UInputAction` assets grouped into layered `UInputMappingContext` assets (for example `IMC_Gameplay`, `IMC_Menu`, and `IMC_Modal`).
- Add and remove mapping contexts by priority through `UEnhancedInputLocalPlayerSubsystem` when switching between gameplay and modal overlays.
- Avoid scattering raw `WasInputKeyJustPressed` checks across actors or HUD widgets; route gameplay and UI actions through the active mapping context or UI activation stack.
- For gamepads, follow [Game controller support](../../game-controller-support/SKILL.md) and its [Unreal notes](../../game-controller-support/references/unreal.md). Limit vibration messages in a PlayerController base class from the start.

## Choose CommonUI vs. plain UMG or Slate

- **Default to CommonUI** (`UCommonActivatableWidget`, `UCommonActivatableWidgetContainerBase` stacks, `UCommonInputSubsystem`) when the game has nested menus, modal overlays, Back/Cancel navigation, or controller plus mouse/keyboard switching. CommonUI centralizes activation, focus restoration, input mode switching, and Back handling.
- **Choose plain UMG or Slate deliberately** only for single-screen tools, minimal inspection rooms, or debug sandboxes with no nested modal stack—and still keep input routing owned by one PlayerController or subsystem.

## Focus, Back routing, and transitions

- Build the whole loop before the second screen: main menu, a playable place, pause, back to the main menu, and quit. Follow [give every screen a way back](../../game-ui-review/SKILL.md#give-every-screen-a-way-back), with one shared Back action and a visible control that calls it.
- Make display the first settings page in that loop. Follow [Game display settings](../../game-display-settings/SKILL.md) and its [Unreal notes](../../game-display-settings/references/unreal.md) before laying out other screens.
- Define up front whether Back/Cancel cancels an active entry transition or is gated until the screen settles, and test both early and settled presses on every modal.
- Restore focus to a valid control whenever a modal or overlay pops so gamepad and keyboard navigation never strand the player.
- Pair screen typography with [Interface typography](../../interface-typography/SKILL.md) and check live routes, replacement screens, and input gaps with [Focused Game Playtest Audits](../../game-playtest-audits/SKILL.md).
