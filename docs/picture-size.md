# Resolution

The engine makes all its pictures from one size chosen as it starts (`external/decomp/docs/notes/picture-size.md`).
`set_picture_size` (`src/sparks_of_hope/picture_size.*`) writes another height there, 16 to 9, before the game starts. So the choice in the menu
(`PlayerOptions::picture_lines`) is used from the next start, and the card says so.

The engine's own limit for the memory of its pictures, 300 MB, grows with the number of pixels. Without that it runs out in a battle
at 1440p or 4K and the game ends.

`SPARKS_PICTURE_LINES=1440` sets it for one run.
