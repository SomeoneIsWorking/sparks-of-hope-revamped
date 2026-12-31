---
id: 0037
title: In play all is black but for the menu and traces of coins
status: resolved
symptom: a black picture in play; the menu and traces of coins show
state_items: [S003]
tags: [graphics]
created: 2026-12-29
updated: 2026-12-31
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

**Still black** with a newer version, in a new game (the same player, 2026-12-30). What was tried here on an RX 6700 XT, one pass of the frame at a time:

- Without the two draws of the main light all is dark, Mario is a dark shape and only what glows shows, which fits the player's words best. An all-zero colour table (pass `5080180ae12069c1`)
  leaves the interface alone. Zero or NaN from the other passes gives a picture that is darker but not black.
- Lists of whole numbers were read and written as floats, which Vulkan leaves undefined. Fixed (switchport issue 0034), but with zeros in their place the picture here is almost right, so
  it is not the cause by itself.

What fails on that card can only be measured on it. After 15 seconds and again after 2 minutes of play the log now gets a few values of everything each pass of one frame made
(`PlaySample`, `/sample`), about 18 KB. `tools/read_sample.py` shows it, and beside a log of the same
scene from here only what is zero in one of them or not a number. Two runs here differ in one buffer.

In 0.6.1 (2026-12-30). The player was told, and asked once for the log of a run that is still black, 30 seconds into play.

**Gone** (the same player, 2026-12-31): the game starts, everything is seen, and it runs well on the ROG Xbox Ally X. No log of a black run is needed any more.

- Which version it was is not certain. The report names 0.6.0, but the log beside it is still the first one, of 0.4.0. On 2026-12-30 at 07:48 UTC the newest version was still black, and that was 0.6.0.
  The next one with a change to what is drawn on that card is 0.6.1, where lists of whole numbers are read and written as such (switchport issue 0034).
- So that undefined reading is the likely cause, on a driver that answers it differently from those here. It was never shown on such a card.
- `PlaySample` stays: it is what a next report of a wrong picture on a card that is not here needs.
