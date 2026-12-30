---
id: 0020
title: Black screen on Windows with an NVIDIA card, the graphics card stops answering
status: investigating
symptom: only a black screen; the log says "the graphics card stopped answering" for every batch, three seconds after the window opened
state_items: [S020]
tags: [nvidia, windows, graphics]
created: 2026-12-25
updated: 2026-12-30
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

The same player's log of 0.1.1, passed on the same evening, separates two faults:

- The loss. 0.1.1 played for 22 s and 7161 batches, with its memory imported and through the same shader objects and descriptor buffers, and
  lost the card about when the title's landscape starts: here that is batch 7876, where 63 new shaders come at once. Until then 13 shaders are
  in use. 0.1.1 made each shader at its first use. 0.1.2 makes them all in the background before the first picture, its one change to
  graphics, and is lost in the first batch with shaders, all three of which 0.1.1 had used for thousands of batches. So the card is lost once a certain
  shader exists, whether it is used or not. Which one is not known.
- The black picture before the loss, which 0.1.1 has with the opening's films. Probably the clip distances corrected in 0.2.0.

NVIDIA's forum describes such a fault: a shader with much private memory loses the card for all others, on Windows (383848, 393078, up to driver
621.47, the player's). The size does not fit: the largest private array of 458 shaders here has 4 KB (compute e48b2187a2ec7c46, first used in batch
7883), and by the thread's numbers an RTX 3050 would take over 100 KB.

Not the cause: imported memory, and shader objects with descriptor buffers as such, both of which 0.1.1 had. A report of texel buffers that read
zeros through that pair (392275, 621.40) could still spoil the picture later.

Since 0.2.2 the game ends with a message when the card is lost, and the log, `game.log`, has every unfinished batch, its
shaders and the driver's account of the fault. The control channel's `/lose-graphics` shows it.

0.2.2 is published since 2026-12-25 (`a5ecdff`). Left: a player with an NVIDIA card on Windows who tries it.

The second player's log of 0.2.2 (RTX 3050, 2026-12-25) has the driver's account: an invalid write at 0x4e8b000, in no memory pool. The oldest unfinished
batch is the first with shaders. Of its three only compute shader 2bfafd36213e473c writes: a storage image of 1x1x6, a small 3D colour table. So the
sentence above that a certain shader's existence loses the card is only one reading. Left, none proven:

- The driver cuts the image's address to 32 bits. The low address fits. Forum thread 388845 has that for descriptor heaps and an allocation flag not used here.
- The driver's scratch memory for shaders is too small (393078), though the sizes do not fit.
- Shaders are made while the card works: since 0.1.2 in the background from the start, in 0.1.1 at first use, most of them with the title's landscape.

From 0.2.3 on the log tells these apart (switchport issue 0024): it names the image an address belongs to, also by its lower 32 bits, and after a loss
the port tries on the newly opened card a buffer write, an image write, a draw, each recorded shader and all of them at once, channel `trial`. On an
AMD card nothing of it loses the card. 0.2.3, published on 2026-12-25 (`3b4da1b`), cures nothing. Next: a log of 0.2.3 from an NVIDIA card.

A second run of 0.2.2 on the RTX 3050 was lost as soon after the window (0.94 s and 0.98 s) with a write at 0x4fa4000. The work that did it counted as finished
and is not in the log, so it does not say whether a shader ran. 0.3.0 lists the last finished batches (switchport issue 0024).

The first log of 0.2.3 (RTX 3050, 2026-12-25) rules some of this out. Writes at 0x4eb4000 and 0x4f9c000 were in no memory pool and in no image the port
knows, also not by the lower 32 bits; the 3D colour table is at 0x15bc3c00. So a cut image address is unlikely (images with memory of their own are not
covered). The trial there: a buffer write, a 3D image write and a draw work, also with each of 63 recorded shaders made and while all of them are made.
A shader was recorded only after it was made, so the one that was being made at the loss may be missing.

The addresses look like memory the driver keeps for itself, such as its scratch memory for shaders. That is a guess. 0.3.0 asks more: it marks every
command, so NVIDIA's driver can name the one the card had reached, records a shader before it is made, and tries a shader with 4 KB of memory of its
own and memory shared with the game. It keeps the log as `graphics-card-lost.log`, and the message has the result.

The user, 2026-12-25: the full diagnosis belonged in the first version players were asked to try; round after round makes them sour. So they are
asked once more, for 0.3.0, which has plan 0016, the way emulators draw on NVIDIA cards, together with the whole diagnosis.

0.3.0 is published since 2026-12-26 (`b5df8f4`). Lost on purpose, both packages leave `graphics-card-lost.log` beside `game.log` within seconds, with the
result in it. Left: a player with an NVIDIA card who says whether it plays, or sends that file.

GitHub issue 3 (2026-12-26): the same loss with 0.2.3 on Windows with a GeForce RTX 4060, at 24 s. Its trial too finds no shader that does it, 63 tried. To be
tried with 0.3.0.

On Linux a GeForce RTX 4090 draws the start of the game since its player was asked to try 0.3.0 (issue 0014, 2026-12-26). That card never lost the device, so
it says nothing about this fault. Windows is still unknown.

GitHub issue 4 (Lexyana82, 2026-12-26): 0.3.0 plays on Windows 10 with a GeForce RTX 3080, driver 621.47: the first NVIDIA card on Windows that does. The missing picture of issue 0014 is a driver fault
with shader objects and descriptor buffers together. The lost card may come from the same pair: zeros in place of addresses or sizes could make it write anywhere. That is likely and not
proven, and Lexyana82 says so too. 0.1.1 played 22 s with the pair, which fits a shader that reads such a buffer later on. The three cards that were lost (RTX 5070 Ti, 3050 and 4060) have not
been reported on with 0.3.0.

**The RTX 3050 plays** (RecompLauncher 231708, 0.6.0, Windows 11, driver 621.47, 2026-12-30): one of the three cards that were lost. With pipelines and imported memory, 4K with FSR
Quality runs at a steady 52 to 60 pictures a second in play and in films, by the player's word. The RTX 5070 Ti (231601) and the RTX 4060 (GitHub issue 3) have not been heard from yet.
