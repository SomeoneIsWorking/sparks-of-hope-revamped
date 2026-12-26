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

The user on the goal (2026-12-26): a phone is likely too slow for the game, and playing there is not the aim. The phone says which features the plain way
may use, and is a real device to try it on, so that NVIDIA cards run without the suspected ones. So nothing is spent on speed on the phone, an Android
version, touch or storage. Correct drawing there with the Card trial is enough, and the cost that counts is the one on desktop cards.

## Progress

The work is on switchport's branch `plain-way`, not yet on its `main` and not pinned here.

- Done: the phone's driver has been compared with all that `pipelines` needs. Its full list is switchport's `docs/cards/adreno-722.json`, so the phone is
  not needed for that any more. Beyond the two gaps above it lacks 64-bit numbers in shaders, the smallest-LOD and residency features and 8 samples, and
  its limits are smaller: 128 MB for a storage buffer, 64 bytes of alignment for buffers, 64 KB for a uniform buffer.
- Written: `ShaderUse::Plain`. The state goes into the pipelines, each memory pool has a copy on the card, and what the program flushed and what
  shaders wrote is copied each batch. The device opens with the phone's features and limits only.
- Done: the Card trial runs that way with the renderer's own parts and looks at the results (memory changed by both sides over 40 batches, a draw with
  vertices, blending, a channel mask). It passes on the phone and on the Radeon, where the validation layer reports nothing about it.
- To do: the games themselves that way, under the validation layer; the same frames as the present ways; pipelines and compile time in a title, a world
  and a battle; the cost; the default on NVIDIA.
- Not verified on the phone: textures, depth, indexed and indirect draws, texel buffers. On NVIDIA: nothing, nobody here has such a card.
