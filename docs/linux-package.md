# The Linux package

`tools/build_appimage.py` makes `build/release/Sparks_of_Hope_Revamped-x86_64.AppImage` and its `.zsync`.

- Compiler, Ubuntu 22.04's libraries, SDL3 and FreeType come from the shared `external/target-platform`, so the build machine's own libraries
  never get in. libc++ and FreeType are linked statically; SDL3 and the two managed libraries lie in `usr/lib`.
- Inside: the program, those libraries, `recomplauncher.json`, the menu entry with its icon, and every licence.
- The tool refuses a package with a game file or key, a folder of the build machine, a need for a glibc newer than 2.35 or for another
  library, or public keys other than the release's.
- The CMake cache is made anew each time, so a trial's key or version does not stay behind.
- The file name never changes: the updater looks for exactly it.

A release is built on the maintainer's machine through `external/self-update/tools/release_signing.py build` from clean checkouts, then signed there.
The private key is never in the repository, in GitHub or in a log.

## Before a release

The user's rule (2026-12-31): no release goes out that does not work. Both packages, the very files that are uploaded, are played first with
`tools/check_package.py`, each with Sparks of Hope and the AppImage with Kingdom Battle as well, and the pictures are looked at. The tool starts a package as a player's
copy starts: its files were chosen in the port, and no `SPARKS_` variable names them. A check that starts the game in a way of its own hid the fault of
0.6.6 (`docs/issues/0056-no-start-with-one-setting-too-many.md`).
