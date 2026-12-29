---
id: 0015
title: The port asks for the game files at each start
status: resolved
symptom: the window that asks for the game, its update and the keys comes at every start, though they were chosen before
state_items: [S017]
tags: [setup, linux]
created: 2026-12-25
updated: 2026-12-29
---

Reported on GitHub in issue 1 on 2026-12-25, passed on by the user: version 0.1.2 on CachyOS.

Not reproduced on Fedora with the released AppImage and a home folder of its own: the choice is in `files.cfg` and the next start uses it,
also after Game files was picked in the game's options, which asks once.

The reporter's answer (2026-12-25): the same with the AppImage alone and through RecompLauncher, and `files.cfg` holds the right places. So the
port's folder is kept. In 0.1.2 only two things then lead to the window: one of the three files is not there at that moment (a drive that is
mounted only once something opens it, for example), or `files.choose` in `options.cfg` stays on. Neither is shown yet. 0.1.2 does not say which.

The next version does: the window names the file that is gone, and the log names the file the choice is kept in, how many games it has and
each file that is not there. The reporter's next log tells.

Read through again for 0.2.1:

- A folder that cannot be written ends the port with "the choice of files cannot be kept" and the reason; it does not ask again in silence.
- A drive that is not mounted yet brings the window, which names the file. The choice stays kept and works again once the drive is there.
- `files.choose` was turned off in `options.cfg` only by the running game. When the game ended before that, each start asked again. It is now
  kept as soon as the files are chosen. Whether this is what the reporter has is not known.

The reporter says on 2026-12-25 that 0.2.3 remembers the files. Resolved.
