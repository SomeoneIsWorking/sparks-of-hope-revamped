# Sparks of Hope: Revamped

The PC port of Mario + Rabbids Sparks of Hope (0100317013770000, update 1.6.2225577). Global rules come from
re-harness; this file holds only this repository's facts.

- `docs/design.md`: the decisions. Findings about the game's program go to
  `external/decomp` or, for Kingdom Battle, `external/kingdom-battle-decomp` (checkouts beside this one: `sparks-of-hope-decomp`,
  `kingdom-battle-decomp`) first, never here. `docs/codemap.md`: where code goes. Everything that is not about this title goes in
  `external/switchport`.
- The player's files are named in `.env`: `SPARKS_GAME_FOLDER`, `SPARKS_KEY_FOLDER`. Read only. No game file, key or
  anything made from them enters git or leaves the machine it is on. The Ally holds the player's own copy and keys, so it may run the game from those.
- Build: `cmake --build build/agent`, configured with `-DSWITCHPORT_DIR=<shared/switchport>` for work on both at once.
- The player's build is `build/player`, made from the pinned submodules by `tools/player_build.py` (through the build
  queue). The entry "Sparks of Hope (test)" starts it with `bootstrap.py --built`: rebuild it after each landed change.
- `tools/build_appimage.py` makes the release's Linux package in `build/release`, `docs/linux-package.md`.
- `tools/check_package.py <package>` plays a package as a player starts it; no release goes out without it, `docs/linux-package.md`.
- `tools/build_windows_zip.py` makes the release's Windows package, `docs/windows-package.md`. `tools/run_wine.py` runs it or `build/windows`
  (configured with target-platform's `provision windows`) under Wine.
- `tools/install.py ally --games <folder> --keys <folder>` puts `build/player` on the Ally (`~/Games/sparks-of-hope`) and in its openSU.
  Fedora's openSU starts the menu entry above, so it follows `build/player` by itself. Reinstall after each landed change.
- The player's saves are in `~/.config/sparks-of-hope-revamped/saves`. No tool run touches them: `run_hidden.py` keeps its own,
  and a test of the player's start sets `XDG_CONFIG_HOME` and `XDG_STATE_HOME`. A player's run takes any free control
  port and logs it.
- Run: `tools/run_hidden.py --seconds N --debug <channels>`; the log is `scratch/run/run.log`. The control channel on
  port 7391 answers `/state` (what the game is doing, such as "main menu" or "playing"), `/threads`, `/calls` (how often the program called each host function), `/graphics`, `/frame` (BMP), `/skip-opening`, `/quit`; `/hold?a+down` holds buttons and with `leftup` or
  `rightright` a stick of the first controller inside the game, `/hold` lets go, to look at a menu no command opens.
- `SPARKS_FRAME_LIMIT=30` starts at the console's rate (60 without it); `/frame-limit?30` changes it during a run.
- `/free-cores?1` lets the game's threads take any idle core during a run, `/free-cores?0` keeps them on the console's again (the default).
- `/update` tells what the "Updates" card shows and `/update?next` does its next step; `tools/check_update.py` uses them on a package.
- `/window?2560x1440` gives a run's window that size; a hidden one starts with 1280x720, so its pictures have 720 lines unless `SPARKS_PICTURE_LINES` is set.
- `/language?5` changes Sparks of Hope's language during a run, `docs/language.md`.
- `/files` opens the window for game files beside the running game, `/files?<path>` drops a file on it, `/key?Return` presses a key in the port's own queue.
- `/lose-graphics` behaves as if the graphics card was lost: the game ends with a message.
- `SPARKS_PICTURE_UPSCALING=1` to `4` has FSR enlarge the scene, from Quality to Ultra Performance; `/upscaling?1` changes it during a run, 0 is off.
- `SPARKS_WORKERS=3` gives the engine the console's three threads for a picture (4 without it).
- `tools/read_timeline.py` shows where the time of a picture goes in a run: cores, threads, renderer, graphics card.
- `SPARKS_FULLSCREEN=1` starts full screen; F11 or Alt+Enter changes it. A hidden run opens a hidden window when there is a
  desktop session, and nobody's input reaches it.
- `SPARKS_SETUP_PICTURE=<file>` shows the screen that asks for the game files without a window, gives it `SPARKS_SETUP_FILES`
  (paths parted by `:`) at `SPARKS_SETUP_WIDTH` and `_HEIGHT`, and leaves its picture for `external/setup-ui/tools/frame_png.py`.
- `SPARKS_GAME_FOLDER` with a folder for each game, parted by `:`, has both; `SPARKS_TITLE=kingdom-battle` or `sparks-of-hope` plays one
  of them, which a hidden run needs. `SPARKS_CHOOSER_STEPS` draws the choice of games unseen, `docs/game-chooser.md`.
- `/start-file?0` goes from the title into the first saved file, once `/state` says "main menu"; `tools/scene_save.py` makes a save that starts in
  any world or battle. Sparks of Hope only so far.
- `SPARKS_ARGUMENTS="-word -word"` is the program's command line; the words it knows are in the decomp's `docs/notes/command-line.md`.
- `SPARKS_WATCH=main+0x1234,...` logs the arguments each time the program reaches those places.
- `SPARKS_SHADER_USE=pipelines` draws as on NVIDIA cards, with pipelines and descriptor sets, `objects` as on the others,
  `objects-sets` with shader objects and descriptor sets, which `objects` means on NVIDIA cards,
  `plain` with nothing a phone's driver lacks, the program's memory copied (`docs/plans/0030-one-plain-way-for-phones-and-nvidia.md`).
- `SPARKS_PREPARE=known` prepares only the shaders that runs drew with, not what the game loads, to compare the two; `MESA_SHADER_CACHE_DISABLE=true` with it is a first start for the driver.
- `SPARKS_SHADER_FOLDER=<folder>` keeps every shader as SPIR-V, named by hash and stage; `/draws` lists one frame's
  draws with their shaders and textures, and `/texture?at=<address>&before=<shader hash>&layer=<n>` returns a texture's
  texels just before that shader's first use. The game reuses memory within a frame, so without `before` they may be another
  texture's. `/memory?at=<address>&bytes=<n>` returns the graphics card's memory, all numbers in hexadecimal.
- `/sample` has the log get a few values of everything each pass of the next frame made; a player's log has two such samples, `docs/issues/0037-black-in-play.md`.
- `SPARKS_SOUND_FOLDER=<folder>` records the game's sound as WAV files, hidden runs too, with silence where it came late;
  `external/switchport/tools/check_sound.py` finds silence, gaps and clipping in them.
- `tools/survey_modules.py` lists what the game's program imports.
