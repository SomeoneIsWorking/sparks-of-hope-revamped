---
id: 0030
title: One plain way of drawing for phones and NVIDIA cards
status: in-progress
created: 2026-12-26
---

The user's idea (2026-12-26): make the renderer work with what a phone's driver has, and draw the same way on NVIDIA cards, so that the features under
suspicion (issues 0014 and 0020) are never switched on there.

What is there already: since 0.3.0 NVIDIA cards get switchport's `pipelines`, which opens the card without shader objects and descriptor buffers. This plan
makes that way ask for less; it does not have to go around the fault again.

What the phone tried (Adreno 722, plan 0023) lacks that `pipelines` needs:

1. VK_EXT_extended_dynamic_state3: the state it sets while drawing becomes part of a pipeline where the driver cannot set it. More pipelines, so more
   to compile while playing; how many has to be counted first.
2. Both ways to share the program's memory with the card (VK_EXT_map_memory_placed, VK_EXT_external_memory_host): the renderer then needs its own copy
   and has to know what the program changed. The largest part, and it costs speed.

The user made it plain the same day: NVIDIA cards draw exactly as the phone does, its way with memory included, even where their driver offers more. So
there is one plain way with the phone's features only, the default on NVIDIA cards and on any driver that lacks the rest. It can be chosen on every card,
which lets it be proven and measured here on a Radeon.

The drawing alone is not a phone version: the program, the .NET libraries, storage and touch are untried on Android.
