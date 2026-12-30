# The port's settings in Kingdom Battle

The pause menu's Options page has two rows, Camera X-Axis and Vibration Feature, and Credits once the story is over. The port's settings
(`port_settings`, those of Sparks of Hope without the language, `docs/settings-menu.md`) follow as rows of the same kind. `OptionsPage`
(`src/kingdom_battle/options_page.*`) owns them; it says what changes at which node, `GraphNodes` does it (`docs/graph-nodes.md`).

| Graph | Nodes | Its part |
|---|---|---|
| `pause_menu_manager`, `dlc03_pause_menu_manager` | 877, 957 | Which row is selected, what a press does, the line that explains the row |
| `pause_menu_generic`, `pause_menu_generic_new` | 2690, 2817 | Drawing the rows |

- **How many**: the count of rows in the manager grows by the port's; what it was says which rows are the game's own.
- **A press** left or right in a row of the port goes the way of one in Camera X-Axis, whose setting is written back unchanged, so the game
  plays its own sound. The port changes its option there. A setting that starts something (`Setting::act`) answers to either side.
- **Rows in view**: four have room. The page draws that many, its row numbers moved on by the first one in view, which follows the selection.
- **Words**: the name of a setting, its choice in capitals as the game writes them, and the choice's description in the line of the page,
  which has room for some 50 letters.
- The options are the port's, kept in its file (`docs/settings-menu.md`, Threads), not in the game's save.

Check in a hidden run: a saved file, plus, Options, down past the game's rows.
