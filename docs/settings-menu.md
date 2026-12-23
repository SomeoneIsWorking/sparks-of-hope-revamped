# The port's settings in the game's menu

The settings screen is the game's own, reached from the ship and from the pause menu. The port's settings are cards under Interface
and Controls.
What the screen is made of is described in the decomp, `docs/notes/settings-menu.md`.

| Part | Owner |
|---|---|
| Which settings there are, and what a choice does | `menu_entries`, `src/menu_entries.*` |
| The cards and the presses | `SettingsMenu`, `src/settings_menu.*` |
| Their words | `GameText`, `docs/game-text.md` |
| The choices and their file | `PlayerOptions`, `src/player_options.*` |

- **The cards.** The game's list of settings is text; `list_rule` adds an entry for each setting (`docs/data-pages.md`). The space comes
  from the layout of the list, the notes its makers left, the words that have translations and the words the list itself gives, which the translations replace. The fields must stay but may be empty,
  and so must the carriage returns: without either the game drops the whole list.
- **Identities.** Each card needs an identity the game knows. Six are in its list without an entry: `ColorBlind`, `SubtitleBackground`,
  `BoatSteering` and `Vehicle`, which nothing uses, and `SpeakerSetup` and `MenuLanguage`, which the script still answers to until the
  port takes them over. More settings need new names in the game's list of identities.
- **The value shown.** The screen's script picks a card's number by identity (`script_enum_select`); for these the port gives it.
- **A press to either side.** The script has one node for less and one for more, both choosing by identity. For these the port
  changes its own option there and sends the script on to the sound of a change. The two nodes are told
  apart by where they send the experience setting.
- **Reset** (Y, then confirm) leads through one node of the script with an output for each section. The port sets back its own
  settings of that section there.
- **Threads.** The game's threads only set the option. The main loop sees the change, applies it and writes the file.

The file is `options.cfg` beside the folder of the saves, so a run by tools has its own. An option's name
in capitals after `SPARKS_`, such as `SPARKS_FRAME_LIMIT`, comes before the file for one run.

Check in a hidden run: title, A until the ship, left, A, down four times, A.
