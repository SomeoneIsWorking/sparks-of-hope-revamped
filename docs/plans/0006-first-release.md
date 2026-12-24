---
id: 0006
title: First public release, 0.1.0
status: in-progress
created: 2026-12-23
---

Asked for on 2026-12-23 (Fedora, passed on by the coordinating session): the port is good enough to be offered through Quiver and
RecompLauncher. Both need a public repository with a release.

## Parts

1. The settings in the game (plan 0005), first.
2. Xbox pictures in the game's hints, buttons by their place on the pad as on the Switch: Xbox B confirms.
3. A setup screen for the game, its update and the keys instead of `.env`; it says what is wrong with a file and lists the CRC32 of
   each accepted one.
4. A controller through the real input path, in menus and a battle.
5. A Linux AppImage; Windows next.
6. `recomplauncher.json` at the top, README and notes that say how far the game was played and what is missing, four pictures.
7. The `go-public` audit of this repository and switchport, before either is made public.
8. The released package set up on the ROG Ally as a new player would, then both installed copies follow it.

## Progress

- Parts 1 and 2. Part 3 with good files and wrong ones, without its file dialog (`docs/game-files.md`).
- Part 4 with a pad of SDL's, menus and a round of the first battle: moving, aiming, passing the turn, the enemies' turn.
- Part 5 for Linux: `tools/build_appimage.py` (`docs/linux-package.md`); the package starts on the ROG Ally with nothing set up before.
- Part 6: `recomplauncher.json`, the README with four pictures.
- Part 7: all four repositories are public, and a fresh clone builds.
- Installed copies on Fedora and the ROG Ally, both in openSU; the Ally's by `tools/install.py`.
