---
id: 0035
title: On Windows an NVIDIA card is kept busy by reading the program's memory
status: investigating
symptom: 25 to 50 pictures a second at 4K on an RTX 3080 with the card 99% busy; players find it no faster than an emulator
state_items: [S008, S020]
tags: [nvidia, windows, performance]
created: 2026-12-29
updated: 2026-12-30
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
The fall in the temple is not looked at yet.

**Stutters at first drawing** (their idea: make known pipelines at the start). The renderer made each pipeline when it first drew with it, 2.2 s of waiting in the first 20 s of Beacon Beach with the driver's
cache off, here on AMD in the NVIDIA way. Now they are made in the background, from the player's earlier runs and from a list that comes with the port (switchport issue 0035, `docs/needed-lists.md`):
1 ms of waiting on a first start there. In 0.6.3. A place that neither knows still stalls once. How it is on an NVIDIA card only a player can say.

Answered on GitHub issue 5 with 0.6.3 (2026-12-30). Lexyana82 also tried a reserve of two finished pictures that a thread of its own presents on a second queue: steadier movement even on known ways, for some 33 ms
more delay (`docs/ideas.md`).
