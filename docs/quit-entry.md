# Leaving the game from its menus

On the console the system ends a game, so neither game has an entry for it. The port adds QUIT GAME to both.

`QuitEntry` (`src/quit_entry.h`) holds the entry's words and whether the player took it. A game's thread calls `quit()`; the main loop in `src/main.cpp`
sees `wanted()` and ends as for a closed window: threads stopped, saves closed, exit code 0. A question always comes first. In the middle of a game it says
that everything since the last save is lost.

## Kingdom Battle

`QuitRows` (`src/kingdom_battle/quit_rows.*`) changes nodes of the game's menu graphs (`docs/graph-nodes.md`; which nodes are which is in the decomp's
`docs/notes/graphs.md`).

- **Pause menu**, in a chapter, a battle and the add-on: each list of rows counts one more, and the page draws the port's name in the last. The game's
  own last row is Quit to Main Menu. When the port's row is taken, the game is told that one and opens its question; the words are the port's, and a yes
  goes to `QuitEntry` instead of the game.
- **Title**: one more row, and the list starts a row higher, since it ended at the edge of the screen. The game's question before Versus Mode is used the
  same way, without its wait of 3 s.
- The page is drawn for other menus too. The pause menu sets a flag each time it shows its first page, and only a page after that gets the row.

Check: from the title and from the pause menu take QUIT GAME, answer no, take Quit to Main Menu and see the game's own question, then take QUIT GAME and
answer yes: `tools/run_hidden.py` reports exit code 0. The add-on's menu follows the same reading but needs a save past World 1, and has not been run.
