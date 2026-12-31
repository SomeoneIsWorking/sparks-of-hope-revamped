# The port's settings in the game's menu

This is Sparks of Hope; `docs/options-page.md` is Kingdom Battle.

The settings screen is the game's own, reached from the ship and from the pause menu. The port's settings are cards under Interface
and Controls.
What the screen is made of is described in the decomp, `docs/notes/settings-menu.md`.

| Part | Owner |
|---|---|
| Which settings there are, and what a choice does | `port_settings`, `src/port_settings.*`, for both games |
| The cards and the presses | `SettingsMenu`, `src/sparks_of_hope/settings_menu.*` |
| Making room in the game's lists | `src/sparks_of_hope/menu_lists.*` |
| Where the scripts choose by identity | `ScriptChoices`, `docs/script-choices.md` |
| Their words | `GameText`, `docs/game-text.md` |
| The choices and their file | `PlayerOptions`, `src/player_options.*` |

- **The cards.** The game's list of settings is text; `list_rules` adds an entry for each setting (`docs/data-pages.md`). A page keeps its
  size, so the space comes from what the game does not need of the list, in this order until it fits: the notes its makers left, the
  words of its own cards, which the translations replace, the tabs, the names of texts in lists, digits of two
  numbers, the names of the cards, and the spaces around the equals signs. The fields must stay but may be
  empty, and so must the carriage returns: without either the game drops the whole list. The log
  says how many bytes are left. A section cannot move to another page, since the screen finds sections by their place in the list.
- **Identities.** Each card needs an identity the game knows. Six are in its list without an entry: `ColorBlind`, `SubtitleBackground`,
  `BoatSteering` and `Vehicle`, which nothing uses, and `SpeakerSetup` and `MenuLanguage`, which the script still answers to until the
  port takes them over. From `P1` on they are the port's own, added to the game's file of names, as many as there are cards. The scripts have no
  pins for those, so the port gives them the pin of an identity the script knows and then puts its own number in.
- **The value shown.** The screen's script picks a card's number by identity (`script_enum_select`); for these the port gives it.
- **A setting with more than four choices**, the language, has a card with two faces. Each press shows the other face with the words of
  the next choice, because every face costs room in the list. Such a card has no bar of positions (`myGaugeNumber` 0).
- **A press to either side.** The script has one node for less and one for more, both choosing by identity. For these the port
  changes its own option there and sends the script on to the sound of a change.
- **A button** (`Setting::act`), the version check or QUIT GAME, is an `InputBox` card like the game's "Redeem Your Code". The scripts choose its picture and
  its prompt by identity, so it takes the inputs of the game's button (`kGameButton`). Which picture that is stands in the card itself (`kButtonIcon`): the rocket of the
  section Online, from the game's sheet of these icons. A press of the confirm button reaches the one node
  that has the output of the game's button wired. The words of the prompt come from `Setting::action` of the button that is chosen, and the
  card's words are looked up all the time.
- **Which node is which** is read from the wires of the loaded script (`ScriptNodes`, `src/sparks_of_hope/script_nodes.*`), never from node numbers: those differ
  between the title's menu and the pause menu.
- **Reset** (confirmed) leads through one node of the script with an output for each section. The port sets back its own
  settings of that section there.
- **Threads.** The game's threads only set the option. The main loop sees the change, applies it and writes the file.

The file is `options.cfg` beside the folder of the saves, so a run by tools has its own. An option's name
in capitals after `SPARKS_`, such as `SPARKS_FRAME_LIMIT`, comes before the file for one run.

Check in a hidden run: `/hold?plus` in a saved file, then Options, Settings, Interface.

## What may be a setting

The user's rule for all ports (2026-12-29): only what a PC game has, which is display, graphics quality, sound, controls, language, extras and saves. How the port runs the
program (translation, accuracy, threads, caches, ways to draw) is the port's choice; a developer has the `SPARKS_` variables in `AGENTS.md`. None of those has ever been a
setting or been kept in `options.cfg`, so no player can be stuck with one.
