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

The title screen shows 60 a second.

## Done when

- The castle, the map and a battle each show 60 new pictures a second on the Fedora PC.
- Walking, animation, timers, films and sound keep their speed, measured against the 30 a second build.
- The rate is a setting that takes effect without a restart.
