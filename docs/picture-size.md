# Resolution

The engine makes all its pictures from one size chosen as it starts (`external/decomp/docs/notes/picture-size.md`).
`set_picture_size` (`src/picture_size.*`) writes another height there, 16 to 9, before the game starts. So the choice in the menu
(`PlayerOptions::picture_lines`) is used from the next start, and the card says so.

`SPARKS_PICTURE_LINES=1440` sets it for one run.
