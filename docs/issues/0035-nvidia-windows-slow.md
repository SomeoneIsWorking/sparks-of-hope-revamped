---
id: 0035
title: On Windows an NVIDIA card is kept busy by reading the program's memory
status: investigating
symptom: 25 to 50 pictures a second at 4K on an RTX 3080 with the card 99% busy; players find it no faster than an emulator
state_items: [S008, S020]
tags: [nvidia, windows, performance]
created: 2026-12-29
updated: 2027-01-01
---

GitHub issue 5 (Lexyana82, 0.4.0, RTX 3080, driver 621.47, Windows 10), and RecompLauncher 233514 (40 pictures a second) and 236265 (small stalls and faults), cards not named.

Measured by Lexyana82, the same view of Beacon Beach at 2160p, middle time of a picture:

| Way | Program's memory | ms |
|---|---|---|
| pipelines | imported, the default | 40.6 |
| plain | copied | 16.6 |
| pipelines | copied | 17.6 |
| pipelines | only pools in the CPU's cache copied | 16.8 |

The last three are held by the limit of 60. So the card spends its time reading meshes and constants over PCI Express out of the program's memory.

**Fix** (switchport issue 0031): an NVIDIA or Intel card with memory of its own gets a copy of the pools that are in the CPU's cache. For an NVIDIA card on Windows only a player can say.

In 0.5.0 (2026-12-29).

A player on an RTX 5080 with Windows finds 0.5.0 much better and mostly steady at 4K, and wants more speed (RecompLauncher 239359, 2026-12-30).

Lexyana82 (GitHub issue 5, 2026-12-30): in the temple 0.5.0 and 0.6.0 fall to 40 to 53 pictures a second at 4K, and the card is less busy there, so it waits for something; 1440p stays at 60.
**The temple here** (2026-12-31, `scene_save.py --world 134BD4BB601AA45C00005D357556B717 --explore`, where the party starts, RX 6700 XT, drawn at 4K in the NVIDIA way with pools copied, nothing else on
the card): 60 pictures a second, 11.8 ms of the card's work a picture, at most 22 ms between two; about 0.3 MB a picture comes back to the program. So the fall does not show here. Their spot in the temple
may be another, and nothing of NVIDIA's driver or of Windows is in this run. The run at 1440p drew at 4K as well, so the two sizes are not compared.

**Stutters at first drawing** (their idea: make known pipelines at the start). The renderer made each pipeline when it first drew with it, 2.2 s of waiting in the first 20 s of Beacon Beach with the driver's
cache off, here on AMD in the NVIDIA way. Now they are made in the background, from the player's earlier runs and from a list that comes with the port (switchport issue 0035, `docs/needed-lists.md`):
1 ms of waiting on a first start there. In 0.6.3. A place that neither knows still stalls once. How it is on an NVIDIA card only a player can say.

Answered on GitHub issue 5 with 0.6.3 (2026-12-30). Lexyana82 also tried a reserve of two finished pictures that a thread of its own presents on a second queue: steadier movement even on known ways, for some 33 ms
more delay (`docs/ideas.md`).

The RTX 3050 player (RecompLauncher 231708, 2027-01-01) had falls from 60 to 31 pictures a second at 4K further into the game since
about 0.6.2, and was about to try 0.6.9. The log sent is one minute of 0.6.9 and has no fall in it.
