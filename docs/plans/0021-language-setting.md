---
id: 0021
title: A setting for the game's language
status: in-progress
created: 2026-12-25
---

Asked for by a player on RecompLauncher (231688), passed on by the coordinating session on 2026-12-25: can the language be changed? A console's game
follows the console's language. The port has always said American English, unless `SPARKS_LANGUAGE` names another for one run.

## Design

- A setting LANGUAGE under Interface in both games, used from the next start, with the languages that game really has. It is kept in
  `options.cfg` as `game.language` and listed in `recomplauncher.json`.
- The first start takes the computer's language if the game has it, otherwise American English.
- The port's own words stay English (`docs/caveats.md`).

## Languages

Sparks of Hope has ten in its files (`moria/localization/packages`): English, French, French (Canada), German, Italian, Spanish, Spanish (Latin
America), Dutch, Portuguese (Brazil), Russian.

## Done when

Each game shows its menus in every language of its list, chosen in its settings, and a start without a choice speaks as before on an English computer.
