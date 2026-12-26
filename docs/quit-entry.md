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

## Sparks of Hope

`QuitRow` (`src/sparks_of_hope/quit_row.*`).

- **Pause menu.** Its rows stand in the game's readable list of menus, one list for each situation, and once more for each add-on. `list_rule` puts the port's
  row before Photo Mode in every list, or after Quit to Main Menu. The running version has these lists in other places than the first one, so they are
  known by what they hold.
- **The question.** A row's kind decides what it does, and a kind the scripts don't know asks nothing. The port's row has the kind `FleeToPlanet`, which no list uses
  and which has the game's question before fleeing a battle. The game's own Flee to Planet has another kind but asks with the same text. So `QuitRow` sees
  which row's question was picked last, and puts in its own words only for its row. A yes to that row goes to `QuitEntry`.
- **Title.** Its few choices are a scene, not a list. The settings behind its ship can be extended, so QUIT GAME is also a card under Interface, there and in the pause
  menu's settings. A card has no question of its own: the first press changes its words to one for 8 s, and a second press in that time ends the game.

Check: pause in a battle; Flee to Planet, Quit to Main Menu and QUIT GAME each ask their own question; cancel, then confirm QUIT GAME: exit code 0. From the title: ship,
Interface, QUIT GAME, wait 8 s and see the words go back, then press twice: exit code 0. The add-ons' menus get the row too and have not been run.
