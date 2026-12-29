---
id: 0004
title: Heavy scenes, and native code for the costly parts of the game
status: in-progress
created: 2026-12-23
---

Asked for on 2026-12-23: try the heaviest scenes of the game, and make them faster by putting native code in the place of
translated functions where that pays. Confirmed on 2026-12-24, during the work on the first minutes' stutter: anything heavy may be
made native wherever it fits, there too.

Added on 2026-12-24: this may be left out where the game already runs well enough. So the slow scenes are measured again with 0.1.2 first,
and work goes on only where one of them stays below 60.

## Design

1. A set of heavy scenes, each reached again by the same steps from a kept save: walking on Beacon Beach, a battle with many
   enemies and effects, and the later worlds. Asked for on the same day: find in the program how it loads a world or a battle, so
   that heavy ones can be started directly, or made on purpose (many enemies and effects at once), instead of played up to.
2. A profile of each on the ROG Ally, alone on the machine, with translated blocks grouped by the function they belong to.
3. Replacements in the order of what they cost over all scenes. A function qualifies when its inputs and outputs are known and
   a test compares the native version with the translated one on the same data.
4. Each replacement is kept only when the processor time of a picture falls by more than the spread between runs.

## Progress

- A saved game is readable text and names its world, and for a battle each enemy (`external/decomp/docs/notes/scenes.md`):
  `tools/scene_save.py` makes a save that starts in any of the game's 134 worlds, or a battle with other enemies.
- The port's own largest cost went first: textures were compared on every picture though none had changed. On the ROG Ally, alone:
  standing on Beacon Beach 145 to 133 million cycles a picture, walking there 52.7 and 53.9 to 54.1 and 56.2 pictures a second.
- No translated function costs more than 1.8% of a walk on Beacon Beach; the first 26 together cost 15%.
- First tour, on the ROG Ally, alone, pictures a second in the scene right after loading: autumn, desert, observatory and the final
  boss's world 60; the winter world 49; the spring world 38 to 54 while it still loads. Everywhere but there a conversation or story
  scene was on screen, so walking is not measured; walking in the final boss's world is 57.
- The first battle with four large enemies in it: 60. Twelve enemies sharing its four places crashed the game, so
  `scene_save.py` wants a place for each.
- `tools/read_timeline.py --chain` shows what the pictures waited for, one after another: only that path is worth replacing.
- The winter world, 48 to 55, settled spring world 60. In winter the four workers' own code is most of the path, no function above 0.4 ms
  of a picture of 20.7; 4 ms of it a ready worker waits for its core, 2.8 of them behind the drawing thread (#16) on core 2.
- Letting threads take any idle core was tried: 54.7 and 50.0 without, 55.2 and 53.7 with, and more processor time. Not proven, not landed.
- Measured again after 0.1.2 (2026-12-24, ROG Ally, alone, balanced power, stretches of 24 s): walking on Beacon Beach 56.7,
  56.4 in one run and 56.3, 54.1 in another, standing there 60; the winter world 50.3, 52.0 walking, and 47 to 50 in the conversation before
  it in another run. Neither holds 60, so work went on.
- What the pictures wait for, one after another: 15 ms of the workers' own code, spread over many functions, 1 ms of the main thread, and 2.9 ms
  in which a ready worker waits for its own core although on average half of the four are idle, half of it behind the drawing thread on core 2.
- Free cores landed: a ready thread takes any idle core (`/free-cores?1`, switchport `docs/threads.md`). Compared within one run, turned on
  and off every 8 s, four times each: Beacon Beach 58.7, 59.1, 58.9, 57.6 with it and 56.7, 56.4, 55.1, 54.7 without; the winter world 51.7,
  55.1, 55.2, 56.7 with it and 49.1, 51.4, 54.6, 53.7 without, in another run 53.6 to 55.1 against 48.6 to 52.0. The waiting falls to 1.2 ms. It costs a
  tenth more processor time a second. That it helps now and did not before may be due to the translations all cores share since 0.1.2.
- Free cores in other places, one run each: the battle with four large enemies and the castle hold 60, and all five starts went well.
- Tried and left out: one or two spare cores beside the four, 53.2 to 54.7 in the winter world against 53.6 to 55.1 without. The drawing thread's sleep
  of 1 ms between two looks at its queue stands for less than 0.2 ms of the path, and the main thread waits less than 0.1 ms for a core, so neither was changed.
- Nothing replaced: what is left is 1 to 2 ms too much of the workers' code, with no function that stands out.
- Off again by default on 2026-12-24: the user doubts that 2 to 3 pictures a second are worth the risk, and threads that shared a core on
  the console can now overlap. It stays a switch for test runs; any wider use needs the user's word and long clean runs.
- One run of 24 minutes with free cores ended without a fault: 11 minutes of walking and swimming on the beach, 12 in the team menu. It never
  reached a battle.
- The translator's scalar floats were kept in vector registers instead of going through a general one at each load and store (dynarmic, branch
  `scalars-and-large-pages`; its random programs agree with Unicorn). Beacon Beach's spring scene, 2026-12-30: 161 to 170 million instructions a picture with it, 161 to 167
  without, so nothing gained; the cycles followed the load of the machine. Left out. Large pages for the program's memory and the translated code are on that branch too, not judged.
