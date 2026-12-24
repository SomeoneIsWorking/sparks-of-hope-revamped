# The pictures of buttons

Both games keep the buttons they show as textures: Sparks of Hope one sheet of all (`external/decomp/docs/notes/settings-menu.md`), Kingdom
Battle one texture for each button and a grey one for each that does nothing now. `ButtonPictures` (`src/snowdrop/button_pictures.*`) draws on them
before the graphics card gets them, through `ButtonSheet`. Which textures, told by a hash of their content, and what goes where is each title's
`button_pictures()`. No picture of the game is kept or changed on disk.

- **Which.** Automatic shows the letters of the first controller: Switch letters for a Switch one, Xbox letters for any other and for the
  keyboard. The player can fix either (`PlayerOptions::button_style`).
- **Buttons go by place.** The game's A is the right button, as on the console, so an Xbox pad shows B there. With the bottom button as
  confirm (`PlayerOptions::bottom_confirms`) A and B change places, in the input (`Controllers::set_bottom_is_a`) and in the pictures.
- **The art** is the `gamepad-xbox360` set of `external/port-assets` in its colours, drawn during the build by `tools/draw_buttons.py`.
  Switch letters are the game's own. In Kingdom Battle A and B cannot be swapped, being textures apart, so with the bottom button as confirm
  their letters are drawn anew from the outlines of `gamepad-flat`.
- **The icon of Controls** in the settings of Sparks of Hope is on another sheet. With Xbox pictures its Joy-Cons become the pads of the `devices` set.
- **A change shows at once.** The renderer uploads the sheet again from the game's memory (`nvn/redrawn_pictures.h` in switchport).

Check in a hidden run: the settings screen, Interface, BUTTON PICTURES; in Kingdom Battle the title screen and Options.
