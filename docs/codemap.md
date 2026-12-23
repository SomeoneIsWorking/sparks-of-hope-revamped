# Codemap

| Place | Owns |
|---|---|
| `src/main.cpp` | Putting the parts together |
| `src/config.*` | The only reader of the environment |
| `src/control_channel.*` | The loopback port tools use |
| `src/scripted_controller.*` | Player one's controller as tools hold it, otherwise the player's own |
| `tools/run_hidden.py` | One hidden run with its log |
| `tools/survey_modules.py` | What the game's modules import and export |
| `external/switchport` | The Switch runtime; its own codemap says where things are |
