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
  The cost of translation goes away. This has to be built and proven in switchport; an ARM64 PC or a phone is enough for it.
- Drawing: the plain way (plan 0030) needs only what a tested phone's driver has, an Adreno 722. Its speed there is not known, and it copies the program's memory.
- Memory, heat and the graphics card's speed decide which devices can play it. A test build on such a device says more than its data sheet.
- Also needed: the app, its files and saves, packaging, and somebody with the device.

First step when it starts: a small ARM64 program of switchport's tests running directly on a phone, then the title screen.
