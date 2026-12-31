---
id: 0058
title: Freezes the first time an action or effect appears, mostly in battles
status: resolved
symptom: the picture stands still for a moment the first time certain actions and effects are seen, on a ROG Ally Z1 Extreme with Windows 11
state_items: []
tags: [performance, shaders, windows, amd]
created: 2026-12-31
updated: 2026-12-31
---

GitHub issue 12 (2026-12-31), a player on 0.6.7. The player suspects shaders and pipelines, would wait a few minutes once before the first game
for a longer preparation that is kept, and offers to try builds. Belongs to plan 0055 and goes before issue 0057.

Order of work: find what is still made during play and why, in a small test before any run of the game; see that the log names each freeze's cause;
prepare everything known at the start if that takes no long wait, else as an option. A list that ships holds nothing of the game's files.

**Cause, as far as files tell (2026-12-31):** the port prepares only what its lists or the player's own earlier runs drew with, and the lists come from a few hours of play. Of the 1594 shader
translations in one real player's file, 683 are not on the list (43%). Each is translated and compiled while the picture waits; on Windows with AMD graphics the pipeline
comes on top. The log did not name a freeze's cause in 0.6.7.

**Fix:** switchport issue 0039. The port prepares in the background what the game loads, with the state such shaders usually have, and the log gets a `pause` line
for each late picture with what it waited for. The shipped lists took in what more play had recorded: 2189 shaders instead of 1492, 2385 pipelines instead of 2272.

**Compared (2026-12-31):** one battle as a first start with pipelines, no driver cache and 43% of the list taken out, by `SPARKS_PREPARE=known` and without it. Shaders translated late 143
against 35, pipelines made late 250 against 118. Both draw the battle right.

There is no option for a long preparation before the game: the preparation runs while the game loads, and only shaders the game has loaded can be prepared.

Not looked at: a real Windows PC. Some freezes the first time will remain; the `pause` lines of a player's log say what they waited for.
