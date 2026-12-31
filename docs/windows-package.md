# The Windows package

`tools/build_windows_zip.py` makes `build/release/Sparks_of_Hope_Revamped-windows-x86_64.zip` on Linux.

- Compiler, SDL3, FreeType and zlib come from the shared `external/target-platform` (llvm-mingw Clang) and are linked statically. The two
  managed libraries are DLLs beside the program, linked with Microsoft's libraries from `xwin`.
- Its files lie at the top of the ZIP: the program, the two DLLs, `recomplauncher.json`, and every licence in `licenses`.
- The tool refuses a package with a game file or key, a folder of the build machine, a DLL that neither Windows nor the package has, or public
  keys other than the release's.
- The program's names and folders may hold any letter (its manifest asks for UTF-8), and it has an 8 MB stack.
- The file name never changes: the updater looks for exactly it, and replaces the files of the program's folder.

Before a release it is played as `docs/linux-package.md` says.

Trial: `tools/run_wine.py --build <unpacked ZIP>` runs it as user Łukasz from "Łukasz's games"; `--shown` opens the window as for a player, in a
display nobody sees. An update is tried as in `docs/updates.md`, with `--test-key` and `--test-version`.
