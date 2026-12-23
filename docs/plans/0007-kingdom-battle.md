---
id: 0007
title: Mario + Rabbids Kingdom Battle in the same port
status: planned
created: 2026-12-23
---

Asked for on 2026-12-23: the first game belongs in this project too. It is much lighter, and emulators run it with ease, so little is
wanted beyond it: a frame rate setting and a resolution setting.

## What is known

Title 010067300059A000, update 1.9.589692. Read from its files, nothing run yet:

- The same engine: Snowdrop, its data in `sdf` archives, and the program knows the same `fpslimit` option that gives Sparks of Hope its 60.
- 461 of its 599 imported functions are ones Sparks of Hope imports too. The other 138 are mostly the C library, sockets, controllers and amiibo.
- Of the 478 graphics functions it names, two are not named by Sparks of Hope: `nvnDeviceApplyDeferredFinalizes`, `nvnQueueAcquireTexture`.
- An older system library, and one more program module (`subsdk0`) with the shader compiler's functions.
- The player's update file ends in `.nsp_c04fcbeb`, which `find_packages` passes over.

## Design

1. One program for both games: what is tied to Sparks of Hope's addresses (workers, film player, collector threads, frame limit) becomes
   that title's own part, chosen by the title found in the player's files.
2. Its start, title, first battle and saves through the shared runtime. Whatever is missing goes in `external/switchport`.
3. 60 pictures a second, with animation, logic and films checked for running at the right speed.
4. Resolution, made once in switchport and used by both games (S009).
5. Its findings in a decomp repository of its own.
6. A choice between the two games at the start when the player has both.

## Progress

- Not started. The settings and the first release (plans 0005 and 0006) come first.
