---
id: 0045
title: No option waits for the next start
status: planned
created: 2026-12-29
---

The user's rule for all ports (2026-12-29): every option takes effect while the game runs, and none carries a note about a restart. For the next release.

Two options of both games break it (`src/port_settings.cpp`); the others already work at once.

- **Language** says "Used from the next start". The game reads the console's language once. To find in the decomp: what loads its texts and voices, and whether
  it can run again from the settings. Plan 0021 has the option itself.
- **Game files** says "The next start asks for files". The window that asks has to open when the option is chosen. Adding the other game needs nothing of the
  running one. Other files for the running game cannot be swapped under it, so the port goes straight to the chosen game by itself, as after an update,
  after a question about unsaved progress.
