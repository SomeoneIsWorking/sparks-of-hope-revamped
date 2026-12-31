---
id: 0058
title: Freezes the first time an action or effect appears, mostly in battles
status: investigating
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

**Fix, written and not run yet:** switchport issue 0039. The port prepares in the background what the game loads, with the state such shaders usually have, and the log gets a line
for each late picture with what it waited for. An option for the player only if the measurement shows a long wait.

Then, in this order: the comparison without the game (`switchport_try_foresight` on a player's file), one run into a battle with nothing kept and the driver's cache off, with
pipelines, before and after; the lists get what players' runs have added since; the same package under Wine.
