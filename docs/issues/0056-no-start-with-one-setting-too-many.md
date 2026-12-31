---
id: 0056
title: 0.6.6 does not start Sparks of Hope for players
status: investigating
symptom: the game ends at once with "the game's settings screen has no room for so many entries"
state_items: []
tags: [settings, release]
created: 2026-12-31
updated: 2026-12-31
---

GitHub issue 9 (2026-12-31), seen by a player and passed on by the user. The port's settings take 12 cards in a player's copy since 0.6.6 added BUTTON ART;
`SettingsMenu` had names for 11 and ended the game over the twelfth. Every player of Sparks of Hope who starts the port the usual way has all 12.
0.6.5 was made the latest release again at once.

Why no check showed it: every test run and the check of the packages named the game's folder with `SPARKS_GAME_FOLDER`, and then the port leaves out the card GAME FILES.
