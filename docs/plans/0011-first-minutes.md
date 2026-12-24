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
   start, threads of low priority translate and build them while the logos show. Preparing shaders ahead was asked for too, on the same day. These files are the player's own and never leave the PC.
4. The very first start is covered by a list that comes with the port (asked for on 2026-12-24): which addresses were reached, how
   often, and facts seen while playing, with no code or bytes of the game. It is gathered from play, the user's own sessions
   included, one merged file for each version of the game. The port's own recompiler works through it on the player's device before play, with
   a progress bar that can be skipped, and again when the port, the game's files, the processor or a mod changes. The player's own list
   stays beside it, and the recompiler still translates whatever neither has.
5. Shaders join that step as far as a list can name them without holding game data: the shader's hash and its state.
6. Functions that run often may be optimised more in that step than there is time for during play.

Before 4 is built, the replay shows what the list saves at a first start, how long the preparation takes on the ROG Ally, and whether
keeping the translated code itself beats translating again.

## Progress

- `switchport_replay_translation` repeats the recorded run's translation without the game: the time the slowest core lost, over the whole
  run, 22.6 s before, 16.1 with shared code, 11.4 with cores translating at the same time, 6.1 with the lighter translator.
- Ruled out: translating ahead along the branches of what was reached. The cores had 30% fewer blocks to do, lost the same time, and
  there was 40% more code.
- Two starts of the game on the ROG Ally, to walking on Beacon Beach, nothing kept before the first: 8.6 s of translating at the first,
  0.05 s at the second. Of 494 shaders only 256 were written down, because the hash that tells contents apart ignored bytes 8 to 15 when the
  first eight are zero; fixed.
- With the hash right, two starts again: 485 shaders in the way of pictures at the first, 16 at the second; the worst pause 1250 ms at the first,
  153 at the second. Design step 3 is done.
- The replay of the whole recorded run on the ROG Ally: 9.8 s lost at a first start, 0.5 s when the list is there; preparing its
  968,000 blocks takes 5.4 s in the background. Keeping the 180 MB of translated code would save at most those 5 s of a start whose logos and
  films last longer, so it is not kept.
- Open: 25 pictures a second for 6 s behind the title while the game loads, at every start, with nothing built or translated then.
- The shipped list (`docs/needed-lists.md`), measured on starts it was not made from: in the replay of a first start 6.7 s lost without it,
  1.1 with it. The game itself, a very first start on the ROG Ally with an empty driver cache: up to walking on Beacon Beach the worst
  pause was 154 ms instead of 1250 and no shader was in the way of a picture; the battle after it, not in the list then, had pauses of up to 148 ms
  for its shaders, and is in the list now. The preparation took 7.9 s, behind the first logos; nothing waits for it, and there is no progress bar.
- Not done: how often a block runs (design step 4) is not recorded, since nothing uses it before step 6.

