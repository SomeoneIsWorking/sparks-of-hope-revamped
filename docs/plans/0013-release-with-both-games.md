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
- The version is 0.2.0, and `tidy_cache.py release` passed over what changed since `v0.1.2` (38 of 38, at `c2c5c43`). A trial Windows
  package was built from there and its contents checked.
- The trial Windows package plays Kingdom Battle under Wine on Fedora: title, a saved file, into the second battle, its translation in
  advance done in 1.3 s, nothing wrong in pictures or log. The battle was not played on.
- The player's menu entry on Fedora offers both games (build of `ecd788c`); the ROG Ally has the same build and the files of Sparks of Hope only.

- 0.2.0 is published since 2026-12-25. Its AppImage played both games to a battle on Fedora; its Windows package played Sparks of Hope under Wine
  without a battle, and Kingdom Battle there only as the trial package.
- 0.1.2 found and installed 0.2.0 under Wine, but crashed while closing on Linux (issue 0018), so 0.2.1 follows with that corrected.

## Left for 0.2.1, in this order

1. Both packages through `release_signing.py build` from a clean tree at the last commit, and `tidy_cache.py release` again. `docs/linux-package.md` and `docs/windows-package.md` have the commands.
2. Both packages played: Sparks of Hope to a battle on the ROG Ally, Kingdom Battle to a battle on Fedora, and each once as the Windows
   version under Wine.
3. Publishing, once step 2 has passed; the user wants no question before a routine release (2026-12-25): tag, signatures, upload, comparison.
4. 0.2.0 updates itself to it on Linux and under Wine, and a trial package comes back to Kingdom Battle.
5. The installed copies on both machines.

## Not part of it

Threads of the game on any idle core stay off (plan 0004). Wide screens and the rest of plan 0012 come later.
