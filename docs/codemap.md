# Codemap

| Place | Owns |
|---|---|
| `src/main.cpp` | Putting the parts together |
| `src/title.*` | The games the port plays, and what it asks of the part for each; the game is told by its packages |
| `src/known_build.*` | Checking that a game's program is the one version whose addresses are known; each title's `build.h` names it |
| `src/picture_lines.*` | How many lines the pictures have: the chosen ones, or with Automatic those that fit the window |
| `src/snowdrop/` | What the port does to the engine in both games, whatever the addresses: |
| `src/snowdrop/frame_limit.*` | The most pictures a second, `docs/frame-rate.md` |
| `src/snowdrop/picture_size.*` | The size of the pictures and the memory they need, `docs/picture-size.md` |
| `src/snowdrop/upscaling.*` | Which pass stretches the scene, for FSR to do it, `docs/upscaling.md` |
| `src/snowdrop/button_pictures.*`, `button_sheet.*` | Xbox, Switch or keyboard pictures of buttons, `docs/button-pictures.md` |
| `src/snowdrop/key_pictures.*`, `src/button_look.h` | The keys drawn in a button's place; whose buttons are shown |
| `src/snowdrop/graph_nodes.*` | Changing single nodes of the engine's graphs, `docs/graph-nodes.md` |
| `src/snowdrop/data_archive.*` | Reading the data of either game from the player's packages, without running it |
| `src/snowdrop/title_art.*` | The pictures that stand for a game before it runs |
| `src/snowdrop/guest_value.h` | Reading and writing a value in the program's memory |
| `src/kingdom_battle/` | What belongs to Kingdom Battle alone, plan 0007, `external/kingdom-battle-decomp` |
| `src/quit_entry.h` | The entry that ends the game: its words and whether it was taken, `docs/quit-entry.md` |
| `src/sparks_of_hope/quit_row.*` | That entry in Sparks of Hope's pause menu and settings |
| `src/sparks_of_hope/script_choices.*` | Joining in where the game's scripts choose by an enum, `docs/script-choices.md` |
| `src/sparks_of_hope/menu_lists.*` | Texts and room in the game's readable menu lists |
| `src/kingdom_battle/quit_rows.*` | That entry in Kingdom Battle's pause menu and title |
| `src/kingdom_battle/add_on_notices.*` | Leaves out the title's cards about unlocked add-ons, issue 0051 |
| `src/kingdom_battle/options_page.*` | The port's settings in the game's own menu, `docs/options-page.md` |
| `src/kingdom_battle/button_pictures.*` | Which textures of this game are buttons |
| `src/sparks_of_hope/` | What belongs to Sparks of Hope alone, tied to the addresses and data of its one known version: |
| `src/sparks_of_hope/sparks_of_hope.*` | Putting that part together |
| `src/sparks_of_hope/add_on_cards.*` | Leaves out the cards about unlocked add-ons after the title, issue 0052 |
| `src/sparks_of_hope/engine_workers.*` | How many threads share the work of a picture, `docs/engine-workers.md` |
| `src/sparks_of_hope/battle_groups.*` | A repair of how battles place objects, `docs/battle-groups.md` |
| `src/sparks_of_hope/hero_walk.*` | Steady walks and runs of the heroes above 30 pictures a second, `docs/hero-walk.md` |
| `src/sparks_of_hope/interface_areas.*` | The interface's areas and the sizes that follow their content, above 1080p, `docs/interface-areas.md` |
| `src/sparks_of_hope/film_player.*` | A repair of the game's film player, `docs/film-player.md` |
| `src/sparks_of_hope/interface_loading.*` | A repair of the order in which the menus' files and their type come, `docs/interface-loading.md` |
| `src/sparks_of_hope/collector_threads.*` | A repair of how two threads of the game start, `docs/collector-threads.md` |
| `src/sparks_of_hope/picture_size.*` | Where the size of the pictures goes in this program |
| `src/sparks_of_hope/button_pictures.*` | Where the buttons are on this game's sheets |
| `src/sparks_of_hope/settings_menu.*` | The port's settings in the game's own menu, `docs/settings-menu.md` |
| `src/sparks_of_hope/script_nodes.*` | How the nodes of a loaded script of the game are wired |
| `src/sparks_of_hope/game_text.*` | The port's words in the game, `docs/game-text.md` |
| `src/sparks_of_hope/life_cycle.*` | Which stage the game is in, for `/state` |
| `src/sparks_of_hope/opening.*`, `src/kingdom_battle/opening.*` | Skipping the logos and films before the title, `docs/opening.md` |
| `src/sparks_of_hope/data_pages.*` | Changes to the game's data as it is unpacked, `docs/data-pages.md` |
| `src/config.*` | What a run is told by the command line, the environment and RecompLauncher; the file of its log |
| `src/game_files.*` | Where the player's own files are, kept between runs, `docs/game-files.md` |
| `src/game_library.*` | Which games the player has |
| `src/game_choice.*`, `src/chooser/` | Which one this run plays, and the window where the player chooses, `docs/game-chooser.md` |
| `src/file_judge.*` | What a chosen file is, and what is wrong with it |
| `src/setup_screen.*` | The window that asks for the files, before a game or beside a running one |
| `src/files_request.h` | GAME FILES pressed in a running game, handed to the main loop |
| `tools/draw_setup_art.py` | The picture and emblem of that window |
| `src/player_options.*` | What the player chose for the port, kept in a file, `docs/settings-menu.md` |
| `src/game_language.*` | The languages a player can choose, their numbers in the options file and their names on the console |
| `src/snowdrop/spoken_language.*` | Changing the language while the game runs, `docs/language.md` |
| `src/port_settings.*` | Which of the player's options the games' menus show, in which words |
| `src/updates.*` | The program's updates as the menu shows them, `docs/updates.md` |
| `src/control_channel.*` | The loopback port tools use |
| `src/play_sample.*` | When the log gets a sample of a frame: twice in a run, once the game is well into play |
| `src/player_input.*` | The players' controllers on their way to the game, and the press that skips the opening |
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
| `tools/opensu_keys.py` | What the menu entries tell openSU, from the package's entry |
| `tools/install_shortcut.py` | This machine's menu and desktop entry |
| `tools/run_wine.py` | One run of the Windows program under Wine, unseen, with its log |
| `tools/package_run.py` | A package's start as in a player's hands, for the two checks below |
| `tools/check_package.py` | One package played from that start, with a picture, before every release |
| `tools/check_update.py` | One package replacing itself with the newest release, through the control channel |
| `tests/settings_menu_test.cpp` | All settings of the port reach the settings screen of Sparks of Hope |
| `tools/run_hidden.py` | One hidden run with its log |
| `tools/read_timeline.py` | Where the time of a picture goes in a running game |
| `tools/survey_modules.py` | What the game's modules import and export |
| `external/decomp` | What is known of Sparks of Hope's program: symbol map and notes |
| `external/kingdom-battle-decomp` | The same for Kingdom Battle |
| `external/port-assets` | Shared art, here the pictures of buttons |
| `external/setup-ui`, `external/RmlUi` | The shared window that asks for files, and what draws it |
| `external/zstd`, `external/bcdec` | Unpacking the pictures of the choice of games |
| `external/self-update` | Finds and installs newer releases |
| `external/target-platform` | The shared compiler and Ubuntu libraries that packages are built with |
| `external/symbol-constants` | Makes `main_symbols.hpp` from the decomp's symbol map during the build |
| `external/switchport` | The Switch runtime; its own codemap says where things are |
