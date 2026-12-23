---
id: 0004
title: Heavy scenes, and native code for the costly parts of the game
status: in-progress
created: 2026-12-23
---

Asked for on 2026-12-23: try the heaviest scenes of the game, and make them faster by putting native code in the place of
translated functions where that pays.

## Design

1. A set of heavy scenes, each reached again by the same steps from a kept save: walking on Beacon Beach, a battle with many
   enemies and effects, and the later worlds. Asked for on the same day: find in the program how it loads a world or a battle, so
   that heavy ones can be started directly, or made on purpose (many enemies and effects at once), instead of played up to.
2. A profile of each on the ROG Ally, alone on the machine, with translated blocks grouped by the function they belong to.
3. Replacements in the order of what they cost over all scenes. A function qualifies when its inputs and outputs are known and
   a test compares the native version with the translated one on the same data.
4. Each replacement is kept only when the processor time of a picture falls by more than the spread between runs.

## Progress

- Nothing replaced yet.
