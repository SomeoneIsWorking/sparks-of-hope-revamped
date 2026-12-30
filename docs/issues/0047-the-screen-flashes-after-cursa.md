---
id: 0047
title: The screen flashes now and then from the rainy island on, after the first fight with Cursa
status: investigating
symptom: the whole screen flashes from time to time
state_items: [S003]
tags: [graphics, nvidia, player-report]
created: 2026-12-30
updated: 2026-12-30
---

A player with 0.5.0 (RecompLauncher 243928; Windows 10, GeForce RTX 2080): runs well otherwise. It starts on the rainy island right after the first fight with Cursa.
Its log: driver 621.14, pipelines, the program's memory imported, nothing lost and no error.

On HEAD with an RX 6700 XT, a saved file at that place of the rainy beach (`scratch/ship-saves`): with the camera still 5,241 pictures with shader objects and 5,500 with
pipelines, and 75 s of walking and looking round with pipelines, without a flash.

**Likely cause**, found there and not proven on an NVIDIA card: the game's shaders make NaN all the time and count on the chip to drop it, which was left to the driver (switchport issue
0033, fixed on 2026-12-30). One such number in a scene spreads over the picture with the glow. To be answered at RecompLauncher when a release has it, as a likely fix that the
player can confirm.
