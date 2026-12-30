# The choice between the games

A player with both games chooses one at the start: their panels side by side, parted by a slanted seam, the chosen one wide and in
colour (the shared Slant Stage format). A player with one game never sees it.

| Part | Owner |
|---|---|
| Which games the player has | `find_games`, `src/game_library.*` |
| Which of them this run plays | `GameChoice`, `src/game_choice.*` |
| The window, input, the steps from choice to start | `GameChooser`, `src/chooser/game_chooser.*` |
| Where the seams are, and how they move | `Panels`, `src/chooser/panels.*` |
| Drawing panels, wordmarks and the band | `Stage`, `src/chooser/stage.*`; its text `Typeface` |
| Which pictures of a game stand for it | `kArt` beside each title's `kTitle` |
| Reading them from the player's packages | `load_art` and `DataArchive`, `src/snowdrop`; `PackageFiles` and `unpack_astc_5x5` in switchport |

- **Which game.** `--title <name>` names one, then `SPARKS_TITLE`; the words are `sparks-of-hope` and `kingdom-battle`. Without that game's files the
  window asks for them, and an unknown name ends the port with exit code 2. openSU and Steam entries start one game this way. `--game`, `--update` and
  `--keys` name one by its files, as RecompLauncher does. Otherwise the choice opens when there are two, on the game played last.
- **A restart into a new version or into files just added** leaves `title.resume` in the options, so the next start plays the same game without asking, once. It comes before `--title` and `--choose-files`. The
  updater gives the new version the environment the old one was first given, so nothing can be handed over there.
- **Pictures** are the games' own, read at each start and kept nowhere. Sparks of Hope has the key art of its menu of stories, Kingdom
  Battle a picture from its museum; both have their wordmark. A game whose pictures cannot be read has a plain tile, and the log says why.
- **Sizes.** The scene covers a chosen panel at one size that a new choice does not change; it grows only while the picked panel opens to
  the whole window. Both wordmarks fit between the seams of the narrow panel.
- **Input.** Left and right, a click on the other panel; A, Start, Enter or a click on the chosen one starts it. The band at the bottom
  shows the buttons of what was touched last. The text is in Liberation Sans, which both games carry.
- The window stays with its last picture until the game's own is there. Closing it ends the port.

Check: `SPARKS_CHOOSER_STEPS=shot,right,60,shot,start,10,shot,60` with `SPARKS_CHOOSER_FOLDER=<folder>` in a hidden run draws it without a
window, leaves `0.bmp` and so on there, and starts the game. A number lets that many sixtieths of a second go by. The log has
`picker: on <game>` and `picker: picking <game>`.

A hidden run draws with SDL's own renderer. In the packages that is the pinned SDL 3.4.18, which leaves black around the wordmarks there
(3.4.22 does not). A window, drawn by the graphics card, is right in both.
