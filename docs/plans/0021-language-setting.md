---
id: 0021
title: A setting for the game's language
status: in-progress
created: 2026-12-25
---

Asked for by two players on RecompLauncher (231688; 232258, Windows 11 with 0.2.2, who looks for it as a region), passed on by the coordinating
session on 2026-12-25: can the language be changed? A console's game
follows the console's language. The port has always said American English, unless `SPARKS_LANGUAGE` names another for one run.

## Design

- A setting LANGUAGE under Interface in both games, used from the next start, with the languages that game really has. It is kept in
  `options.cfg` as `game.language` and listed in `recomplauncher.json`.
- The first start takes the computer's language if the game has it, otherwise American English.
- The port's own words stay English (`docs/caveats.md`).

- The numbers in the file never change (`src/game_language.h`). Automatic is 0. A number the game has no language for counts as the last
  smaller one it has, such as French for French (Canada).
- The languages a game has come from its control data (`services/languages.h` in switchport).

## Languages

Sparks of Hope has ten in its files (`moria/localization/packages`): English, French, French (Canada), German, Italian, Spanish, Spanish (Latin
America), Dutch, Portuguese (Brazil), Russian.

## Done when

Each game shows its menus in every language of its list, chosen in its settings, and a start without a choice speaks as before on an English computer.

Seen on 2026-12-25: both games in German, Sparks of Hope also in French and English, and the choice changed in its menu. Left: the other languages.

In 0.3.0, published on 2026-12-26.

Changed on 2026-12-30: the setting takes effect at once (plan 0045), and it is gone from Kingdom Battle's page. That game has its own LANGUAGE in the title's menu
and keeps it in the save, so the port's setting did nothing there once a save existed.
