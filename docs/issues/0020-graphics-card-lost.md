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
A second report (231708) came the same day: also 0.1.2 on Windows 11, GeForce RTX 3050. There the card refused work about one second after the window
opened.

In the first report the start is normal, the window opens, and the device is lost in batch 175, before the first picture of the title.

What the log and runs here say:

- Batch 175 is the first batch that uses any shader; every run numbers it the same. It has three: compute 2bfafd36213e473c, which clears a
  3D texture, vertex 6a8ba4c68a58f2ce and fragment a2fd782deea18434.
- Two of the three broke Vulkan's rules in 0.1.2: the compute shader wrote to a texture without the capability for it, and the vertex shader
  declared clip distances it never filled in. In all 22 of 171 shaders of a start were invalid. 0.2.0 corrected both; in 0.2.2 `spirv-val`
  accepts all 458 of a longer run. This is the likely cause.
- Against it: the reporter of issue 0014, with an NVIDIA card on Linux, had the same shaders and lost no device. What else differs is the memory,
  `imported` on Windows and `placed` on Linux.
- Another fault, corrected in 0.2.2: textures nothing is bound to got a descriptor without a sampler, which Vulkan does not allow
  (switchport issue 0024).
- Another, corrected in 0.2.2: draws whose number the card decides had a distance of 0 between their arguments, which Vulkan forbids
  (switchport issue 0025). They come in battles, long after the first batch with shaders.
- Starts under the validation layer with its checks of synchronisation and of what shaders do on the card found nothing wrong.

Since 0.2.2 the game ends with a message when the card is lost, and the log, `game.log`, has every unfinished batch, its
shaders and the driver's account of the fault. The control channel's `/lose-graphics` shows it.

0.2.2 is published since 2026-12-25 (`a5ecdff`). Left: a player with an NVIDIA card on Windows who tries it.
