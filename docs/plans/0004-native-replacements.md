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
- Nothing replaced yet.
