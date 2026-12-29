---
id: 0037
title: In play all is black but for the menu and traces of coins
status: investigating
symptom: a black picture in play; the menu and traces of coins show
state_items: [S003]
tags: [graphics]
created: 2026-12-29
updated: 2026-12-29
---

RecompLauncher 238017 (0.4.0): Windows 11 on a handheld, Ryzen AI Z2 Extreme with a Radeon 890M, 14 GB, AMD's own driver 26.11.2 (LLPC). Sparks of Hope at 1080p. The menu is
right; films and play are black, Mario is a dark shape and coins leave traces. Moving works. The log has no error, and shaders were prepared (464 of earlier runs), so
the quick start is as it should be.

The user (2026-12-29): several people report a black screen, so this is to be looked into. The other reports are NVIDIA cards up to 0.2.3 (issues 0014 and 0020).

What is particular here: `objects`, shader objects with descriptor buffers, on AMD's own Windows driver. All tests with AMD cards here are on Linux with Mesa's driver, which shares no
code with it. NVIDIA's driver fails with that same pair (issue 0014). One player with an AMD card on Windows 11 had 0.1.2 run well (231688).

**Change** (switchport issue 0031): only Mesa's driver draws with shader objects and descriptor buffers now; all others use pipelines, as NVIDIA's do.

Tried on 2026-12-29 on an RX 6700 XT with AMD's own open driver for Linux (2025.Q2.1), whose shader compiler is the one in the player's log: Beacon Beach is drawn right with
pipelines and shared memory, and the plain way with copied memory. That driver cannot do shader objects with descriptor buffers, so the black picture itself was not reproduced. Whether it
is gone is for a player with such a card to say.

In 0.5.0 (2026-12-29).
