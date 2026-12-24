# Changing the game's data as it is unpacked

`DataPages` (`src/sparks_of_hope/data_pages.*`) lets a part of the port change a file of the game in memory. The player's files are never written.

- The archive is made of pages of at most 64 KiB, each packed on its own. Every page goes through `sdf_unpack`; the hook sits at its
  zstd branch, after the page is unpacked and before any other thread is told of it.
- The file's name is not known there. A rule names the page's exact size, and its `edit` recognises the content and leaves other pages
  alone.
- A page keeps its size: the game has already set the space aside. An edit that needs room takes it from something the game ignores
  and fills the rest.
- Edits run on the game's threads, several at once.

Check: a run logs one line for each edit that was made.
