# Resolution

The engine makes all its pictures from one size chosen as it starts (`external/decomp/docs/notes/picture-size.md`). The choice is
`PlayerOptions::picture_lines`, 720 to 2160 lines, 16 to 9; `SPARKS_PICTURE_LINES=1440` sets it for one run. It is used from the next
start of the game, and the card in the menu says so.

`src/snowdrop/picture_size.*` owns what the choice means in both games: width, height and the engine's own limit for the memory of its
pictures, 300 MB, which grows with the number of pixels. Without that it runs out in a battle at 1440p or 4K and the game ends. Each
game's `picture_size.cpp` writes them where its program has them, before it starts.

Kingdom Battle draws its scenes at five sixths of the picture's width and height on a television, 1600x900 of 1920x1080, and enlarges
them. The port sets that part to the whole, so the scenes have the lines that were chosen.
