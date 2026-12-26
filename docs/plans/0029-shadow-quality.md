---
id: 0029
title: A shadow quality setting
status: planned
created: 2026-12-26
---

The user's idea (2026-12-26): let the player choose how good the shadows are. It comes after issue 0025, so that it does not hide that fault.

The engine draws its sun shadows in four layers of 1024 texels a side on a docked console and 768 in the hands (`PerformanceModeRunner`). Larger ones
are untried: the memory they take and what else depends on the size have to be looked at first.
