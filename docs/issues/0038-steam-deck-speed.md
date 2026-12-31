---
id: 0038
title: About 40 pictures a second on a Steam Deck
status: investigating
symptom: about 40 pictures a second in the first world on a Steam Deck
state_items: [S008]
tags: [performance, steam-deck]
created: 2026-12-29
updated: 2026-12-31
---

RecompLauncher 236382 (0.4.0). The resolution is not known. The ROG Ally, a stronger machine, has 54 to 57 when walking there (plan 0002).

The same player (2026-12-30) is glad of `--title`. Through RecompLauncher only one launch option is kept, and one in the Steam shortcut does not reach the game, which is the launcher's doing.

## What limits it (2026-12-31, the ROG Ally at 720 lines, walking in the first world)

- Not the graphics card: about 6.3 ms a picture at 800 MHz.
- The processor. With all cores or with four of them (a Deck has four) the scene holds 60 when nothing else runs. With other work on the same
  four it falls to 38 to 52, in the stretches where the power limit takes the clock down to about 2.9 GHz. A Deck has older cores at 3.5 GHz at most and
  15 W for everything, so what counts is the work of the processor for a picture.
- 82% of that is the game's own translated code, 10% the port, 4% the graphics driver. It is spread over 1.5 MB of code, 52 processor
  instructions to a block, so the instructions wait to be fetched as often as they wait for anything else; smaller translations are faster ones.

## Smaller translations (2026-12-31)

Switchport issue 0036: standing in a battle on Beacon Beach, a picture takes 141 to 144 million instructions, not 201 to 203, and a fifth to a third fewer cycles (on a PC with other work). 
On four cores of the ROG Ally, on the mains and alone, standing in the first world, 0.6.6 against the build before, a picture:

| | before | 0.6.6 |
|---|---|---|
| instructions, millions | 138 | 97 |
| cycles, millions | 121 | 74 |
| pictures a second, standing | 60.1 | 60.0 |
| pictures a second, walking | 58.4 | 60.1 |

The Windows program stood still with the first build of this; switchport issue 0037, fixed before the release.

On its battery the Ally holds the clock down: 51 pictures a second at about 1.9 GHz, 33 at about 1.2 GHz. Still open: a real Deck.
