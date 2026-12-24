# The pictures of buttons

The game takes every button it shows from one sheet, described in `external/decomp/docs/notes/settings-menu.md`. `ButtonPictures`
(`src/sparks_of_hope/button_pictures.*`) draws on that sheet before the graphics card gets it. No picture of the game is kept or changed on disk.

- **Which.** Automatic shows the letters of the first controller: Switch letters for a Switch one, Xbox letters for any other and for the
  keyboard. The player can fix either (`PlayerOptions::button_style`).
- **Buttons go by place.** The game's A is the right button, as on the console, so an Xbox pad shows B there. With the bottom button as
  confirm (`PlayerOptions::bottom_confirms`) A and B change places, in the input (`Controllers::set_bottom_is_a`) and in the pictures.
- **The art** is the `gamepad-xbox360` set of `external/port-assets` in its colours, drawn during the build by `tools/draw_buttons.py`.
  Switch letters are the game's own.
- **The icon of Controls** in the settings is on another sheet. With Xbox pictures its Joy-Cons become the pads of the `devices` set.
- **A change shows at once.** The renderer uploads the sheet again from the game's memory (`nvn/redrawn_pictures.h` in switchport).

Check in a hidden run: the settings screen, Interface, BUTTON PICTURES.
