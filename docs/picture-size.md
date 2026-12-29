# Resolution

The choice is `PlayerOptions::picture_lines`, 720 to 2160 lines, 16 to 9; `SPARKS_PICTURE_LINES=1440` sets it for one run. A choice in the menu
counts from the game's next picture on.

Automatic (`kWindowLines`) is the choice until the player makes one. `PictureLines` (`src/picture_lines.*`) then takes the largest such picture that fits
the window in real pixels, once the window has kept a size for 150 ms. A run without a window gets 1080 lines. The swapchain does not widen a picture that is
up to four pixels narrower than the window's room, so it is not blurred.

`snowdrop::PictureSize` (`src/snowdrop/picture_size.*`) owns what the choice means in both games. Each game's `picture_size.cpp` prepares its program
and says where the engine's functions are; the engine's side is in `external/decomp/docs/notes/picture-size.md`.

- **Two sizes**: the engine keeps one for the television and one for the console in the hand, the second in the memory of the first. The port makes the
  first the largest there is, has the game always use the second, and gives the second the chosen lines. So there is memory for any choice.
- **Memory**: the engine's own limit for its pictures, 300 MB, grows with the pixels of the largest size. Without that it runs out in a battle at 1440p
  or 4K and the game ends.
- **A change** happens at the start of a turn of the main loop. The turn before has drawn its picture but not shown it, so the port sends that first,
  as the main loop does later in the turn. Then it queues a function for the drawing thread, which gives the engine the new size and has the window made
  anew, and waits for it. Every picture is thus drawn and shown in one size.

Both games draw their scenes at five sixths of the picture's width and height on a television, 1600x900 of 1920x1080, and enlarge
them. The port sets that part to the whole, so the scenes have the lines that were chosen, or to that of the upscaling (`docs/upscaling.md`).

Check in a hidden run: `/window?2560x1440` gives the window another size, or change the resolution in the options, and take `/frame`. It has the new size, and the picture fills it.
