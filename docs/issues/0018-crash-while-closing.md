---
id: 0018
title: The port can crash while it closes, which stops an update
status: resolved
symptom: 0.1.2 downloads and checks 0.2.0, ends with a segmentation fault and stays 0.1.2
state_items: [S018]
tags: [shutdown, updates]
created: 2026-12-25
updated: 2026-12-25
---

Seen once on Fedora, 2026-12-25, with the released 0.1.2 updating itself from the settings page. 0.1.0 to 0.2.0 all have the fault.

Cause: `src/main.cpp:run` destroyed the settings menu and the updater before `~Game` ended the game's threads, one of which still used them
(switchport issue 0022).

Fix: the running program is the last thing made in `run`, so its threads end first; `switchport_program_test` shows both orders. The running
version does the closing: an update from an older version can still fail this way, leaves the old version in place, and can be tried again.
