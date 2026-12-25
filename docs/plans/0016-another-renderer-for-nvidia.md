---
id: 0016
title: An emulator's graphics part on NVIDIA cards
status: planned
created: 2026-12-25
---

The user's thought (2026-12-25): if the corrections of issue 0014 do not bring the picture back on NVIDIA cards, an emulator's graphics part
could be used there.

It waits for the reporter's answer about 0.2.0.

The shader translator is Ryujinx's already. What differs is how the port hands work to the driver: shader objects and descriptor buffers,
where Ryujinx uses pipelines and descriptor sets, which are known to work on NVIDIA. Two ways, the smaller first:

1. Give `switchport`'s renderer Ryujinx's way of handing over shaders and descriptors, chosen by the card. The rest stays.
2. Put a whole emulated graphics chip under the game. It takes the console's own command lists, so the game's NVN library has to run and the
   console's graphics driver service has to be written, and the port's work above it (preparing shaders, picture size) has to be redone for it.
   Ryujinx's is MIT; the others are GPL and could only be a pinned submodule.
