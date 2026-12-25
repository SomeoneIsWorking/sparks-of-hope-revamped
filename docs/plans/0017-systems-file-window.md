---
id: 0017
title: The files are chosen in the system's own window, also with a controller
status: planned
created: 2026-12-25
---

Wanted by the user for all ports, passed on by the coordinator on 2026-12-25; it goes into the next release that comes anyway.

`src/setup_screen.cpp` has a `FilePicker` of its own over SDL's file dialog. The shared `external/setup-ui` now has `SystemDialog` (393022c),
which takes its place:

1. Move the pin, remove `FilePicker`, and say on the window when the system has no such dialog (`Failed`).
2. Runs by tools set `SDL_FILE_DIALOG_DRIVER=none`.
3. Look at it once with the desktop's real window on Fedora, with a controller too, and under Wine.
