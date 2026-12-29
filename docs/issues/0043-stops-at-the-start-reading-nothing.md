---
id: 0043
title: The game stopped once while starting, reading address 0
status: open
symptom: "read of unmapped memory 0x0 at main+0xe7878, 7 s after the start, during the logos"
state_items: [S001]
tags: [start-up]
created: 2026-12-29
updated: 2026-12-29
---

Seen once on Fedora, 2026-12-29, thread #9 with priority 59, called from main+0xe7444, main+0xf24b4, main+0xfddec, main+0xa83e70. The starts before and after it were fine. It looks like
those of issue 0003: something the engine uses before it is made, with a gap that is longer here.

Read since: main+0xffdb0 makes an object of the type a data file names, and returned nothing: no maker was known for the name yet. So a file was read before the part of the
engine that registers its type had run. The name was not in the log; the next step is to have it there.
