---
id: 0009
title: The game ends in some large battles
status: resolved
symptom: the process is gone as a battle of giants starts, more often at 1440p and 4K
state_items: [S004, S009]
tags: [battle, memory, resolution]
created: 2026-12-23
updated: 2026-12-24
---

Found on 2026-12-23 while trying heavy scenes: 2 of 4 starts on Fedora and one on the Ally.

Two causes:

- The engine allows its pictures 300 MB, whatever their size, so a battle at 1440p or 4K ran out. Fix: the limit grows with the number of
  pixels (`src/sparks_of_hope/picture_size.*`).
- `battle_place_groups` uses three objects where a list has only one left (`external/decomp/docs/notes/battle-groups.md`), at 1080p as well.
  Fix: `src/sparks_of_hope/battle_groups.*`, described in `docs/battle-groups.md`.

With both the battle at 4K ran to its end in 3 of 3 runs on the Ally, and the place that wrote behind the list is no longer reached.
