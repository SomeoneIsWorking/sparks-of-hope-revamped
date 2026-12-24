# Codemap

| Place | Owns |
|---|---|
| `src/main.cpp` | Putting the parts together |
| `src/engine_workers.*` | How many threads share the work of a picture, `docs/engine-workers.md` |
| `src/known_build.*` | The one version of the program whose addresses are known |
| `src/battle_groups.*` | A repair of how battles place objects, `docs/battle-groups.md` |
| `src/film_player.*` | A repair of the game's film player, `docs/film-player.md` |
| `src/collector_threads.*` | A repair of how two threads of the game start, `docs/collector-threads.md` |
| `src/frame_limit.*` | The most pictures a second, `docs/frame-rate.md` |
| `src/config.*` | What a run is told by the command line, the environment and RecompLauncher; the file of its log |
| `src/game_files.*` | Where the player's own files are, kept between runs, `docs/game-files.md` |
| `src/file_judge.*` | What a chosen file is, and what is wrong with it |
| `src/setup_screen.*` | The window that asks for the files |
| `src/player_options.*` | What the player chose for the port, kept in a file, `docs/settings-menu.md` |
| `src/menu_entries.*` | Which of the player's options the menu shows, in which words |
| `src/picture_size.*` | The size of the game's pictures, `docs/picture-size.md` |
| `src/button_pictures.*` | Xbox or Switch pictures of buttons, `docs/button-pictures.md` |
| `src/settings_menu.*` | The port's settings in the game's own menu, `docs/settings-menu.md` |
| `src/script_nodes.*` | How the nodes of a loaded script of the game are wired |
| `src/guest_value.h` | Reading a value from the program's memory |
| `src/updates.*` | The program's updates as the menu shows them, `docs/updates.md` |
| `src/game_text.*` | The port's words in the game, `docs/game-text.md` |
| `src/data_pages.*` | Changes to the game's data as it is unpacked, `docs/data-pages.md` |
| `src/control_channel.*` | The loopback port tools use |
| `src/scripted_controller.*` | Player one's controller as tools hold it, otherwise the player's own |
| `src/help.*` | The words of `--help`, on Windows in the console that started it |
| `run.sh`, `bootstrap.py` | The player's start from a clone: build, then the game |
| `recomplauncher.json` | What RecompLauncher asks for, passes on and shows as settings |
| `data/needed` | Which code and shaders runs of the game needed, translated in advance, `docs/needed-lists.md` |
| `tools/player_build.py` | Building `build/player` from the pinned submodules |
| `tools/package_parts.py` | What the packages share: compiler and libraries, build, licences, checks |
| `tools/build_appimage.py`, `packaging/` | The Linux package, and its icon and menu entry, `docs/linux-package.md` |
| `tools/build_windows_zip.py` | The Windows package, `docs/windows-package.md` |
| `tools/draw_icon.py` | The Windows program's icon from the one in `packaging/`, during the build |
| `tools/draw_buttons.py` | The pictures of buttons as masks, during the build |
| `tools/list_accepted_files.py` | The CRC32 list of the setup window, from `recomplauncher.json`, during the build |
| `tools/settings.py` | Reading `.env` for the tools |
| `tools/install_shortcut.py` | This machine's menu and desktop entry |
| `tools/run_wine.py` | One run of the Windows program under Wine, unseen, with its log |
| `tools/run_hidden.py` | One hidden run with its log |
| `tools/read_timeline.py` | Where the time of a picture goes in a running game |
| `tools/survey_modules.py` | What the game's modules import and export |
| `external/decomp` | What is known of the game's program: symbol map and notes |
| `external/port-assets` | Shared art, here the pictures of buttons |
| `external/setup-ui`, `external/RmlUi` | The shared window that asks for files, and what draws it |
| `external/self-update` | Finds and installs newer releases |
| `external/target-platform` | The shared compiler and Ubuntu libraries that packages are built with |
| `external/symbol-constants` | Makes `main_symbols.hpp` from the decomp's symbol map during the build |
| `external/switchport` | The Switch runtime; its own codemap says where things are |
