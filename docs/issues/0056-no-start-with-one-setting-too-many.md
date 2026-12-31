---
id: 0056
title: 0.6.6 does not start Sparks of Hope for players
status: resolved
symptom: the game ends at once with "the game's settings screen has no room for so many entries"
state_items: []
tags: [settings, release]
created: 2026-12-31
updated: 2026-12-31
---

GitHub issues 9 and 10 (2026-12-31), seen by a player and passed on by the user. The port's settings take 12 cards in a player's copy since 0.6.6 added BUTTON ART;
`SettingsMenu` had names for 11 and ended the game over the twelfth. Every player of Sparks of Hope who starts the port the usual way has all 12.
0.6.5 was made the latest release again at once.

Why no check showed it: every test run and the check of the packages named the game's folder with `SPARKS_GAME_FOLDER`, and then the port leaves out the card GAME FILES.

Cause: `SettingsMenu::SettingsMenu` threw for more entries than its fixed list of names for cards had. Fix: names are made for as many cards as there are, so no number of
settings ends the game. `tests/settings_menu_test.cpp` builds the screen from a player's settings, and from those under a launcher, and fails when one is missing.

So that it cannot hide again: a run by tools has the card GAME FILES too, and `tools/check_package.py` plays each package from a player's own start before a
release (`docs/linux-package.md`). 0.6.6 cannot update itself, since it ends before that, so its players have to download 0.6.7.

Released in 0.6.7 the same day. Both packages were played before that from an empty folder and with settings of 0.6.5, Kingdom Battle in the Linux one up to its first screen.
