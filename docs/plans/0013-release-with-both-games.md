---
id: 0013
title: Release 0.2.0, with both games
status: in-progress
created: 2026-12-25
---

Kingdom Battle was asked for in the same project (plan 0007). 0.2.0 is the first release that has it.

## Done

- The README, the app's description and RecompLauncher's entry cover both games.
- self-update and Lucent are at the revisions the signing tool wants. A restart into a new version goes on with the same game.
- The player's menu entry on Fedora offers both games (build of `ecd788c`); the ROG Ally has the same build and the files of Sparks of Hope only.

## Left, in this order

1. Kingdom Battle's sound at 60 and 30 pictures a second, and playing on through World 1 (plan 0007).
2. `tidy_cache.py release` over what changed since `v0.1.2`; the version in `CMakeLists.txt`; both packages through `release_signing.py build` from a clean tree.
   The compile trees of the packages and the Wine image on the Ally were removed for space, so the first build is a whole one.
   `docs/linux-package.md` and `docs/windows-package.md` have the commands.
3. Both packages played: Sparks of Hope to a battle on the ROG Ally, Kingdom Battle to a battle on Fedora, and each once as the Windows
   version under Wine, where Kingdom Battle has not run yet.
4. Publishing, after the user has said yes to it: tag, signatures, upload, comparison.
5. 0.1.2 updates itself to it on Linux and under Wine, and a trial package comes back to Kingdom Battle.
6. The installed copies on both machines.

## Not part of it

Threads of the game on any idle core stay off (plan 0004). Wide screens and the rest of plan 0012 come later.
