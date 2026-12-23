---
id: 0003
title: The game sometimes ends by itself while starting
status: resolved
symptom: the process is gone within half a minute, during the start-up films
state_items: [S001]
tags: [start-up, films]
created: 2026-12-23
updated: 2026-12-23
---

Seen on the ROG Ally: once in a hidden run, then once in 120 starts, "read of unmapped memory 0x28 at main+0x3553e2c".

Cause: `bink_open` in the game's own film player puts a film on its list before the film's file mutex exists, and the player's file
thread uses it (`external/decomp/docs/notes/films.md`). Code that runs for the first time is translated first, which makes that
short gap long enough to be hit.

Fix: `src/film_player.*` treats a mutex that is not made yet as busy. With the gap held open for 300 ms, 12 of 12 starts ended
without the fix and none of 18 with it.

The port also returned 0 and said nothing when the game stopped on an error; it now shows a message and returns 1.
