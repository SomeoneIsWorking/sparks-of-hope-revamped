---
id: 0044
title: A player reports a fault from inside the game, with a short recording
status: planned
created: 2026-12-29
---

The user wants every project to have bug reports that carry a short recording (2026-12-29, passed on by the coordinator). It comes after the open reports of players.

- A key, and an entry in the game's menu, open the shared form (`shared/bug-report`, its README, "The last seconds") over the stopped game.
- Lucent's `clip_recorder.h` keeps the last 10 to 15 seconds as small pictures with sound, on a thread of its own. The form plays them, and the player decides whether they go along.
- The report also holds the picture as shown, the place in the game, the settings, the graphics card and its driver, the way of drawing, and the log, so a player need not look for
  a file.
- Its cost is measured on the Ally before it is on by default.

Fantastic Quest 0.4.0 is the example.
