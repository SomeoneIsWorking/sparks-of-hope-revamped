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

Fix: `src/sparks_of_hope/film_player.*` treats a mutex that is not made yet as busy. With the gap held open for 300 ms, 12 of 12 starts ended
without the fix and none of 18 with it.

A second cause of the same kind showed once in 43 starts with that fix: "read of unmapped memory 0x1c at sdk+0x37fb04". The game starts
"LoadObjectGC Thread" and "RuntimeDataPackGC Thread" before the event they wait for is made (`external/decomp/docs/notes/collectors.md`).
Fix: `src/sparks_of_hope/collector_threads.*` starts them last. With both threads held in the making of the event, 12 of 12 starts ended without
the fix and none of 12 with it; after both fixes 120 of 120 normal starts were fine. The engine's other thread starts were read and
are in order.

The port also returned 0 and said nothing when the game stopped on an error; it now shows a message and returns 1.
