# The player's own files

The port needs three files of the player: Sparks of Hope or Kingdom Battle, that game's last update and the console's `prod.keys`. They
stay where they are and are only read.

| Part | Owner |
|---|---|
| The three paths, kept in `files.cfg` beside the folder of the saves | `GameFiles`, `src/game_files.*` |
| What a file is, and what is wrong with it | `recognise`, `judge`, `src/file_judge.*` |
| The window that asks | `ask_for_game_files`, `src/setup_screen.*`, over `external/setup-ui` |
| The known copies with their CRC32 | `recomplauncher.json`; the window's list and a check of the README come from it during the build |
| Reading packages | `external/switchport`, `survey_package` and `GamePackages` |

- **Order.** `--game=`, `--update=` and `--keys=` come first, then the choice kept from before, then the window. The window also opens
  with `--choose-files` and after Settings, Interface, GAME FILES. `SPARKS_GAME_FOLDER` and `SPARKS_KEY_FOLDER` skip all of it.
- **Files are judged by content.** A package's tickets name its titles without keys, so another game, an add-on or a second update is
  told before the keys are there. With all three the game is opened and its version compared with the known one (`src/known_build.h`).
- **No CRC32 is computed.** It is for the player to compare; reading 8 GB would take long and other good copies exist.
- **Add-ons** of the chosen game that lie beside the game or the update are loaded too; those of the other game are not.
- **Which game** the packages hold decides the title's part (`title_of`, `src/title.*`), and the update the window
  asks for. The choice kept is one game's; another is chosen by asking for the files again.
- **Opened twice.** The packages are opened to learn the title and again to run it, which makes a start 0.12 s longer (Kingdom Battle
  with four add-ons).
- **RecompLauncher** names the files by argument. All that is written goes to `RECOMPLAUNCHER_DATA`, and its Big Picture mode starts
  full screen for that run.

Check: the setup trial in `AGENTS.md`, with good files, another game, an add-on and key files without `header_key` or without master keys.
