---
id: 0011
title: No stutter in the first minutes, and a cache kept between starts
status: in-progress
created: 2026-12-24
---

The first minutes of a run stutter: the game's code is translated and its shaders are built at the moment they are first needed, and all of
it was forgotten at the end of a run. Asked for on 2026-12-24: a cache on the disk, ahead of other work.

## What one recorded first start showed (ROG Ally, 222 s, no driver cache)

428 of 11,568 pictures took over 25 ms, 58 over 100. Translating code took 33 s over the four cores, 57% of it what another core had
translated already; 623 shaders took 0.9 s to translate and 3.7 s in the graphics driver; textures 1 s.

## Design

1. Translated code is shared by all cores, and cores translate at the same time (switchport `docs/translation.md`).
2. The translator itself does less for each block.
3. Kept between starts, in the player's data folder: which blocks of code were reached, and which shaders with which state. At the next
   start, threads of low priority translate and build them while the logos show. Preparing shaders ahead was asked for too, on the same day. The translated code itself is not kept: a new version
   of the port could not use it. These files are the player's own and never leave the PC.
4. On the very first start, shaders are built on other threads as soon as the game loads them.

## Progress

- `switchport_replay_translation` repeats the recorded run's translation without the game: the time the slowest core lost, over the whole
  run, 22.6 s before, 16.1 with shared code, 11.4 with cores translating at the same time, 6.1 with the lighter translator.
- Ruled out: translating ahead along the branches of what was reached. The cores had 30% fewer blocks to do, lost the same time, and
  there was 40% more code.
