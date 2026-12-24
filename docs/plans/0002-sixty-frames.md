---
id: 0002
title: 60 frames a second
status: in-progress
created: 2026-12-23
---

Asked for by the user on 2026-12-23 (Fedora PC), ahead of the Xbox button pictures: the game is to run at 60 frames a second
instead of the console's 30.

## Design

The engine has a limit of its own that the game leaves unset, which means 30; the port sets it. The game's clock follows real time,
so nothing else is changed. `external/decomp/docs/notes/frame-rate.md` has the details.

## Progress

- ROG Ally, nothing else running, 2026-12-23: 60 a second at the title screen, at Peach's Castle, in the first battle and standing on
  Beacon Beach; 55 to 58 while walking there. The first seconds after loading are slower, while shaders are compiled.
- The largest cost was the runtime's (switchport issue 0015); a fourth worker thread adds a little (`docs/engine-workers.md`).
- Game time over real time is 0.998 to 1.006 at both rates.
- Three walks of 1.5 s at the castle end in the same places at 30 and at 60; the start-up films are within about a second of each other.
- With free cores, which are off by default (2026-12-24, plan 0004): walking on Beacon Beach 56 to 59, the longest of 552 pictures 22 ms.
- Left: the Fedora PC, sound at 60 by ear, and walking at a steady 60 on the Ally.

## Done when

- The castle, the map and a battle each show 60 new pictures a second on the Fedora PC.
- Walking, animation, timers, films and sound keep their speed, measured against the 30 a second build.
- The rate is a setting that takes effect without a restart.
