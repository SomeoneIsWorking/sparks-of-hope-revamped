---
id: 0052
title: Sparks of Hope shows cards about unlocked add-ons
status: resolved
symptom: cards about unlocked add-ons come up in Sparks of Hope as they did in Kingdom Battle
state_items: [S016]
tags: [sparks-of-hope, menu]
created: 2026-12-30
updated: 2026-12-31
---

The user has seen these cards in Sparks of Hope too (2026-12-30) and thinks they need a save from after the prologue. Wanted: none of them, with the add-ons there as before, as in issue 0051.

**Cause:** the game itself. After the press at the title its menu shows a card for each unlocked add-on and weapon skin the player's profile has not seen yet
(`external/decomp/docs/notes/scripts.md`, The cards about unlocked add-ons).

**Fix:** `src/sparks_of_hope/add_on_cards.cpp` has the menus told that there are none. Seen with a profile that has seen no card: before, the first press leads to "New weapon skins
unlocked!", now straight to the choice of the game and its three add-ons.
In 0.6.4.
