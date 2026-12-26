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

Built and landed on 2026-12-26 in switchport (`docs/nvn.md`, Three ways to the driver) and pinned here: `SPARKS_SHADER_USE=plain` on any card. It is chosen by
itself only where a driver lacks what the other ways need. NVIDIA cards keep `pipelines` as their default: it draws for the one player who reported on it
(issue 0014), and `plain` costs about a tenth more. `plain` stays a choice for cards where `pipelines` does not draw. Decided by the coordinating session on
2026-12-26, since the user had no preference; to be looked at again when a card on Windows is reported on.

- **What the phone has** is in switchport's `docs/cards/adreno-722.json`. In the plain way every card is held to its features and limits.
- **Drawing on the Radeon.** Sparks of Hope: title, world, battle, 19 changes of the resolution, 4K. Kingdom Battle: start, title, opening, World 1-1,
  the resolution changed there. Still screens are the same to the last pixel in all three ways; moving scenes were compared by eye.
- **Validation layer:** the same four reports as `pipelines`, none of the plain way's own: number formats read through the wrong kind of texel buffer
  (`format-07753`, three kinds of command) and, in Kingdom Battle, a smooth filter on whole numbers (`magFilter-04553`). Both are in what the ways share and still open.
- **Pipelines:** no more than before. Title 93, world 326, battle 363; about 0.37, 1.15 and 1.25 s of compiling with an empty driver cache, either way.
- **Cost** against `pipelines`, Ryzen 7 5700X and Radeon RX 6700 XT, two starts each, per picture:

  | | Instructions, whole process | Renderer's thread busy |
  |---|---|---|
  | World | 140 to 153 million (+9%) | 4.1-4.6 to 7.5-7.7 ms |
  | Battle | 154 to 171 million (+11%) | 5.5-7.0 to 7.6-11.1 ms |
  | Kingdom Battle 1-1 | 130 to 143 million (+10%) | 4.9-7.6 to 8.1-9.1 ms |

  The game stays at 60 pictures a second here, and nearly all come evenly. In one of six starts in the plain way in a battle it fell to 47 for some seconds, which did not
  come again. The renderer has its own thread, so a processor with room does not show the cost and a weak one may.
- **Why it costs:** the games write meshes without telling the driver, so all memory in use has to be compared once a picture. Comparing less would miss changes.
- **The phone:** the Card trial passes there: memory changed by both sides, vertices, blending, a channel mask. Not tried on it: textures, depth, indexed and indirect
  draws, texel buffers.
- **NVIDIA:** `plain` is not tried, nobody here has such a card. `pipelines` draws on an RTX 4090 under Linux and an RTX 3080 under Windows (issue 0014), so `plain` is not needed there.
