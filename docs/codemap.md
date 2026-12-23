# Codemap

| Place | Owns |
|---|---|
| `src/main.cpp` | Putting the parts together |
| `src/engine_workers.*` | How many threads share the work of a picture, `docs/engine-workers.md` |
| `src/known_build.*` | The one version of the program whose addresses are known |
| `src/film_player.*` | A repair of the game's film player, `docs/film-player.md` |
| `src/collector_threads.*` | A repair of how two threads of the game start, `docs/collector-threads.md` |
| `src/frame_limit.*` | The most pictures a second, `docs/frame-rate.md` |
| `src/config.*` | The only reader of the environment |
| `src/control_channel.*` | The loopback port tools use |
| `src/scripted_controller.*` | Player one's controller as tools hold it, otherwise the player's own |
| `run.sh`, `bootstrap.py` | The player's start: build, log, window |
| `tools/player_build.py` | Building `build/player` from the pinned submodules |
| `tools/settings.py` | Reading `.env` for the tools |
| `tools/install_shortcut.py` | This machine's menu and desktop entry |
| `tools/run_hidden.py` | One hidden run with its log |
| `tools/read_timeline.py` | Where the time of a picture goes in a running game |
| `tools/survey_modules.py` | What the game's modules import and export |
| `external/decomp` | What is known of the game's program: symbol map and notes |
| `external/symbol-constants` | Makes `main_symbols.hpp` from the decomp's symbol map during the build |
| `external/switchport` | The Switch runtime; its own codemap says where things are |
