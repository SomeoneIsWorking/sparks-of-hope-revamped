---
id: 0039
title: Start one of the two games directly
status: done
created: 2026-12-29
---

A player with both games wants a Steam entry for each (RecompLauncher 236382), through a launch option. The user promised it (2026-12-29).

`SPARKS_TITLE` does it already, but is a maintainers' setting. A player gets an argument, the same on Linux and Windows, that skips the choice of games.

Done (2026-12-29): `--title <name>`, `docs/game-chooser.md`. The menu entries also tell openSU about both games (`tools/opensu_keys.py`), so it can show one
entry for each. Tried: with and without the game's files, and an unknown name.
