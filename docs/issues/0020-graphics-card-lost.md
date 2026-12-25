---
id: 0020
title: Black screen on Windows with an NVIDIA card, the graphics card stops answering
status: investigating
symptom: only a black screen; the log says "the graphics card stopped answering" for every batch, three seconds after the window opened
state_items: [S020]
tags: [nvidia, windows, graphics]
created: 2026-12-25
updated: 2026-12-25
---

A player's report on RecompLauncher (231601), passed on by the coordinating session on 2026-12-25: version 0.1.2 on Windows 11, GeForce RTX 5070 Ti.
The start is normal, the window opens, and the device is lost in batch 175, before the first picture of the title.

Not yet known: whether what 0.2.0 corrected (issue 0014) explains it. On Windows the program's memory is `imported`, on Linux `placed`.

Wanted besides the cause: a message when the card is lost instead of a black window, and the driver's own details of the fault in the log.
