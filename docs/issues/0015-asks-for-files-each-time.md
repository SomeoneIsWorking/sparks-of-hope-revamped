---
id: 0015
title: The port asks for the game files at each start
status: investigating
symptom: the window that asks for the game, its update and the keys comes at every start, though they were chosen before
state_items: [S017]
tags: [setup, linux]
created: 2026-12-25
updated: 2026-12-25
---

Reported on GitHub in issue 1 on 2026-12-25, passed on by the user: version 0.1.2 on CachyOS.

Not reproduced on Fedora with the released AppImage and a home folder of its own: the choice is in `files.cfg` and the next start uses it,
also after Game files was picked in the game's options, which asks once.

What fits the report: the files' paths no longer lead anywhere at the next start (a drive that is not mounted yet, a path a file dialog lent
for one run), or the port's folder in `~/.config` is not kept. The log in the report has nothing remembered of earlier runs, which speaks for the
second, unless it is the first run's.

The log now names the file the choice is kept in, how many games it has, and each chosen file that is not there. The reporter's next log tells.
