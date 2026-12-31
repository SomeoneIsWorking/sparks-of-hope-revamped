---
id: 0057
title: Rabbid Peach's skipping stutters going up a small slope
status: investigating
symptom: her skipping animation stutters while she goes up a small slope, not on the way down
state_items: []
tags: [animation, frame-rate]
created: 2026-12-31
updated: 2026-12-31
---

GitHub issue 11 (2026-12-31), a player on 0.6.7; system and frame rate not named.

To settle first: whether the game does the same at the console's 30 pictures a second (`SPARKS_FRAME_LIMIT=30`), or only at a higher rate.

Ruled out by reading the game's files (the decomp's `docs/notes/walking-on-slopes.md`): the level, uphill and downhill clips she blends
differ neither in length nor in step, and the port adds no pictures of its own between the game's.

Left, and only a run can tell: the game switching between two states while she climbs (on the ground, in the air, slipping), or the slope
under her jumping from tick to tick. Look once with her leading up a small slope, at 60 and at 30, with the graph's state and slope logged
for each tick.

Also to log: the smoothed slope beside the raw one. The program smooths it by a set factor (`myLerpFactorForLerpedSlopeInAngles`); whether
that factor is applied per tick, which would follow the frame rate, is not read yet.
