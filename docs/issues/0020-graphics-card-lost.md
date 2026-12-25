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

The second player tried again the same evening: 0.2.1 under the launcher loses the card in the same way, one second after the window opens, and 0.2.2
ends with its message. So the shaders corrected in 0.2.0 are not the cause, or not the only one. The log of 0.2.2 is asked for.

In the first report the start is normal, the window opens, and the device is lost in batch 175, before the first picture of the title.

What the log and runs here say:

- Batch 175 is the first batch that uses any shader; every run numbers it the same. It has three: compute 2bfafd36213e473c, which clears a
  3D texture, vertex 6a8ba4c68a58f2ce and fragment a2fd782deea18434.
- Two of the three broke Vulkan's rules in 0.1.2: the compute shader wrote to a texture without the capability for it, and the vertex shader
  declared clip distances it never filled in. In all 22 of 171 shaders of a start were invalid. 0.2.0 corrected both; in 0.2.2 `spirv-val`
  accepts all 458 of a longer run. It was the likely cause until 0.2.1 failed too.
- Against it: the reporter of issue 0014, with an NVIDIA card on Linux, had the same shaders and lost no device. What else differs is the memory,
  `imported` on Windows and `placed` on Linux.
- Another fault, corrected in 0.2.2: textures nothing is bound to got a descriptor without a sampler, which Vulkan does not allow
  (switchport issue 0024).
- Another, corrected in 0.2.2: draws whose number the card decides had a distance of 0 between their arguments, which Vulkan forbids
  (switchport issue 0025). They come in battles, long after the first batch with shaders.
- Starts under the validation layer with its checks of synchronisation and of what shaders do on the card found nothing wrong.

Suspects left:

- Memory. The first batch with shaders is also the first in which a shader reads the program's memory: the compute shader's constants
  (`cp_c3`) lie in it. Everything earlier only copied. On Windows that memory is imported (VK_EXT_external_memory_host).
- Shader objects together with descriptor buffers. NVIDIA's forum has reports from Windows drivers of the same months in which that pair misreads
  texel buffers (thread 392275, driver 621.40) and descriptor buffers misbehave (382912). Linux drivers were fine with both here.

Ruled out: a driver fault that loses the card once any shader with much private memory exists (threads 383848 and 393078, up to 621.47). The largest shader
here has 5 KB, and it needs 16 KB or more.

Since 0.2.2 the game ends with a message when the card is lost, and the log, `game.log`, has every unfinished batch, its
shaders and the driver's account of the fault. The control channel's `/lose-graphics` shows it.

0.2.2 is published since 2026-12-25 (`a5ecdff`). Left: a player with an NVIDIA card on Windows who tries it.
