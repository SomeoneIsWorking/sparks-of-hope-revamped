# The player's own files

The port needs three files of the player: Sparks of Hope or Kingdom Battle, that game's last update and the console's `prod.keys`. They
stay where they are and are only read.

| Part | Owner |
|---|---|
| The three paths of each game, kept in `files.cfg` beside the folder of the saves | `GameFiles`, `KeptGame`, `src/game_files.*` |
| Which games there are, and when the window opens | `find_games`, `src/game_library.*` |
| What a file is, and what is wrong with it | `recognise`, `judge`, `src/file_judge.*` |
| The window that asks | `src/setup_screen.*`, over `external/setup-ui`; its picture and emblem `packaging/setup-*.svg`, made by `tools/draw_setup_art.py` |
| GAME FILES pressed in the running game's menu | `FilesRequest`, `src/files_request.h`; `main` takes it and calls `add_game` |
| The known copies with their CRC32 | `recomplauncher.json`; the window's list and a check of the README come from it during the build |
| Reading packages | `external/switchport`, `survey_package` and `GamePackages` |

- **Order.** `--game=`, `--update=` and `--keys=` come first, then the choice kept from before, then the window. The window also opens
  with `--choose-files`. `SPARKS_GAME_FOLDER` and `SPARKS_KEY_FOLDER` skip all of it; the first
  may name one folder for each game, parted as in `PATH`.
- **During the game.** GAME FILES, among the port's settings of both games, opens the window beside the running game, which gets no input until everything was let
  go again. With accepted files the window asks whether to start that game now, since what is not saved in the running one is lost; yes starts the port anew into it
  (`self_update::start_again`), no keeps the files for later. The entry is missing when the files were named by argument or environment.
- **A file that is gone.** When a file chosen before is not there, the window says which, and so does the log.
- **Files are judged by content.** A package's tickets name its titles without keys, so another game, an add-on or a second update is
  told before the keys are there. With all three the game is opened and its version compared with the known one (`src/known_build.h`).
- **No CRC32 is computed.** It is for the player to compare; reading 8 GB would take long and other good copies exist.
- **Add-ons** of the chosen game that lie beside the game or the update are loaded too; those of the other game are not. From another folder one of
  them is chosen or dropped in the window: its folder is kept with the game (`add-ons` in `files.cfg`), and everything of that game in it is loaded. For
  a game chosen before nothing else has to be chosen again. `--add-on=<file or folder>` does the same for one run, as RecompLauncher uses it.
- **Which game** the packages hold decides the title's part (`title_of`, `src/title.*`), and the update the window
  asks for.
- **Both games.** The window asks for one game. Opened again it takes that game's files anew or the other's, which are then kept beside the
  first's; the keys chosen before are already filled in. With both there the player chooses at each start, `docs/game-chooser.md`. A game
  whose files are gone is left out, and its place in `files.cfg` stays.
- **Opened twice.** The packages are opened to learn the title and again to run it, which makes a start 0.12 s longer (Kingdom Battle
  with four add-ons).
- **RecompLauncher** names the files by argument. All that is written goes to `RECOMPLAUNCHER_DATA`, and its Big Picture mode starts
  full screen for that run.

Check: `/files` on the control channel opens the window beside a running game, `/files?<path>` drops a file on it and `/key?Return` presses a key there. Before a
start: the setup trial in `AGENTS.md`, with good files, another game, an add-on and key files without `header_key` or without master keys.
