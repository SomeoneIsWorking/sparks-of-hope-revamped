---
id: 0045
title: No option waits for the next start
status: done
created: 2026-12-29
---

The user's rule for all ports (2026-12-29): every option takes effect while the game runs, and none carries a note about a restart. For the next release.

Two options of both games break it (`src/port_settings.cpp`); the others already work at once.

- **Language**, done on 2026-12-30: the engine can change it at any time, `docs/language.md`. Seen in Sparks of Hope's pause menu and in play with German, French
  and English. Kingdom Battle has a menu for it already, so the port's second setting there is gone.
- **Game files**, done on 2026-12-30: the entry opens the window beside the running game, `docs/game-files.md`. Pressed in the menus of both games and closed again;
  Kingdom Battle's files dropped beside a running Sparks of Hope, kept for later once and started at once the other time.
