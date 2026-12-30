# The pictures of buttons

Both games keep the buttons they show as textures: Sparks of Hope one sheet of all (`external/decomp/docs/notes/settings-menu.md`), Kingdom
Battle one texture for each button and a grey one for each that does nothing now. `ButtonPictures` (`src/snowdrop/button_pictures.*`) draws on them
before the graphics card gets them, through `ButtonSheet`. Which textures, told by a hash of their content, and what goes where is each title's
`button_pictures()`. No picture of the game is kept or changed on disk.

- **Which** (`ButtonLook`). Automatic shows what was used last (`shown_look`): keys for the keyboard and while no controller is there,
  Switch letters for a Switch controller, PlayStation shapes for a PS3, PS4 or PS5 one (`Controllers::first_kind`), Xbox letters for any other. The player can fix one (`PlayerOptions::button_style`).
- **Keys** come from switchport's `input/keyboard.h`, the one list of which key is which button, so a picture cannot name another key than the
  one that works. Of two keys for a button the first is shown. A stick or the cross shows its four keys, a line of it two (`draw_keys`).
  A key that a prompt can show but `tools/draw_buttons.py` does not draw stops the build.
- **Buttons go by place.** The game's A is the right button, as on the console, so an Xbox pad shows B there and a PlayStation one circle. `PadGlyphs` (`src/snowdrop/pad_glyphs.h`) has the pictures of each make by place;
  another make is another one of them. With the bottom button as
  confirm (`PlayerOptions::bottom_confirms`) A and B change places, in the input (`Controllers::set_bottom_is_a`) and in the pictures.
- **The art** is the `gamepad-xbox360` and `gamepad-playstation` sets, which share the cross, and the keyboard's caps of `external/port-assets`, drawn during the build by `tools/draw_buttons.py`.
  Switch letters are the game's own. In Kingdom Battle A and B cannot be swapped, being textures apart, so with the bottom button as confirm
  their letters are drawn anew from the outlines of `gamepad-flat`.
- **The icon of Controls** in the settings of Sparks of Hope is on another sheet. With Xbox or PlayStation pictures its Joy-Cons become the flat pad of the `devices` set and, chosen, that make's pad of `controllers`, with keys
  the keyboard.
- **Not changed:** Kingdom Battle's `ui-button_pressthestick`, which does not say which stick it means, and Capture, Home and Power.
- **A change shows at once.** The renderer uploads the sheet again from the game's memory (`nvn/redrawn_pictures.h` in switchport).

Check in a hidden run: the settings screen, Interface, BUTTON PICTURES; in Kingdom Battle the title screen and Options.
