---
id: 0017
title: The files are chosen in the system's own window, also with a controller
status: in-progress
created: 2026-12-25
---

Wanted by the user for all ports, passed on by the coordinator on 2026-12-25; it goes into the next release that comes anyway.

The shared `external/setup-ui` covers the whole question in
`View::choose` (5469b42): the system's window, or where the system has none a list on the setup screen that a controller works.
`Session::refuse` shows a reason of the port's own.

- 2026-12-30: the port uses it, and its own `FilePicker` is gone. The window has the shared module's new look with a picture, emblem and colour of the port's own. Seen on a
  hidden desktop with dropped files and keys. Runs by tools set `SDL_FILE_DIALOG_DRIVER=none`.
- The packages of 0.6.0, on Linux and under Wine: the window at the first start and during the game, and the restart into the game just added.
- Left: a look with the desktop's real file window, and with a controller.
