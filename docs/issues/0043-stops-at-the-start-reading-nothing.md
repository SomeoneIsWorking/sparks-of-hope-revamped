---
id: 0043
title: The game sometimes stopped while starting, reading address 0
status: resolved
symptom: "read of unmapped memory 0x0 at main+0xe7878, 7 s after the start, during the logos"
state_items: [S001]
tags: [start-up]
created: 2026-12-29
updated: 2026-12-31
---

Seen once on Fedora, 2026-12-29, thread #9 with priority 59, called from main+0xe7444, main+0xf24b4, main+0xfddec, main+0xa83e70. The starts before and after it were fine. It looks like
those of issue 0003: something the engine uses before it is made, with a gap that is longer here.

Read since: main+0xffdb0 makes an object of the type a data file names, and returned nothing: no maker was known for the name yet. So a file was read before the part of the
engine that registers its type had run. The name was not in the log; the next step is to have it there.

Seen again on 2026-12-31, with the cause in the log: `ui_system_create` (main+0x2c33ccc) hands the menus' files to loading threads and only then registers the type `UI:Root` that they
need. A thread that comes to it first gets no object and reads address 0. Fixed for 0.6.5 in `src/sparks_of_hope/interface_loading.cpp`: the type is registered first,
`docs/interface-loading.md`. With the gap held open for 300 ms the game stopped at 2 of 2 starts without the change and at none of 2 with it.
