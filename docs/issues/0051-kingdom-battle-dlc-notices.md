---
id: 0051
title: Kingdom Battle stops at the title for notices about unlocked add-ons
status: resolved
symptom: "CONGRATULATIONS! DLC UNLOCKED" cards at the title, one for each add-on, each to be confirmed
state_items: [S016]
tags: [kingdom-battle, menu]
created: 2026-12-30
updated: 2026-12-30
---

The user does not like these cards (2026-12-30, seen on a picture of a run on Fedora). Wanted: the title goes straight to its menu, with the add-ons there as before.

**Cause:** the game itself. After the press at the title, node 1041 of `startpage.muigraph` goes to the cards when the save has not seen one (`external/kingdom-battle-decomp/docs/notes/graphs.md`, The
title's rows); a save sees each once.

**Fix:** `src/kingdom_battle/add_on_notices.cpp` has that node go on to the menu always. Seen with a new save: the first press leads to the menu, with Donkey Kong Adventure and Downloadable Content in it.
The news after the story's end stay.
