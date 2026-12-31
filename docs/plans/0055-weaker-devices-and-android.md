---
id: 0055
title: Weaker devices, perhaps Android handhelds such as the AYN Thor
status: planned
created: 2026-12-31
---

The user's idea (2026-12-31): the port could support weaker devices, perhaps Android handhelds such as the AYN Thor, which they do not own. Not scheduled:
the game runs well on their own devices. It widens the aim of plan 0030, which left playing on a phone out.

## PCs with slower processors

Issue 0038. What is left is better code for the hottest loops and functions: a second translation of each as one piece, with values
kept in registers throughout instead of written back after each block. First measure what share of a picture's time those have; plan 0004 found
no function above 1.8% of a walk.

## Android

- The game's code is made for ARM64, which these devices have, so most of it can run as it is, with only what calls the console's system replaced.
  The cost of translation goes away. This has to be built and proven in switchport; an ARM64 computer or a phone is enough for it.
- Drawing: the plain way (plan 0030) needs only what a tested phone's driver has, an Adreno 722. Its speed there is not known, and it copies the program's memory.
- Memory, heat and the graphics card's speed decide which devices can play it. A test build on such a device says more than its data sheet.
- Also needed: the app, its files and saves, packaging, and somebody with the device.

## First on the user's MacBook Air M2

The user has one (2026-12-31). It has the same kind of processor, so the game's code running as it is can be built and proven there, and a version for
macOS may come of it. To find out first:

- macOS has pages of 16 KB, the console of 4 KB: what the program maps and protects in smaller pieces needs another way.
- Which addresses and registers macOS keeps for itself, against those the program uses.
- Vulkan goes through a layer on Metal; what it lacks of the plain way's needs, as `switchport_try_card` tells.
- Or a renderer on Metal itself, the user's idea: Isaac Marovitz made one for Ryujinx, whose shader translator the port already uses. Its shader part
  (Metal's own shader language) could then serve here. To look up: where that code is kept, its licence, and how complete it is. The drawing itself would be a second renderer in switchport to
  keep up, so the layer is tried first and Metal is the answer where it falls short.
- No fan, so speed is measured after some minutes of play.

First step when it starts: `switchport_try_card` and a small ARM64 program of switchport's tests on that Mac, then the title screen.
