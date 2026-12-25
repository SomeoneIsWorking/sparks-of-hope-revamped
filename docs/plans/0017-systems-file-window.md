---
id: 0017
title: The files are chosen in the system's own window, also with a controller
status: planned
created: 2026-12-25
---

Wanted by the user for all ports, passed on by the coordinator on 2026-12-25; it goes into the next release that comes anyway.

`src/setup_screen.cpp` has a `FilePicker` of its own over SDL's file dialog. The shared `external/setup-ui` covers the whole question in
`View::choose` (5469b42): the system's window, or where the system has none a list on the setup screen that a controller works.
`Session::refuse` shows a reason of the port's own. It has not run inside a port yet.

1. Move the pin and remove `FilePicker`.
2. Runs by tools set `SDL_FILE_DIALOG_DRIVER=none`.
3. Look at it once with the desktop's real window on Fedora, with a controller too, and under Wine.
