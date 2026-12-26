---
id: 0016
title: An emulator's graphics part on NVIDIA cards
status: in-progress
created: 2026-12-25
---

The user's thought (2026-12-25): if the corrections of issue 0014 do not bring the picture back on NVIDIA cards, an emulator's graphics part
could be used there.

0.2.0 did not bring it back, and 0.2.3 neither (issue 0020). Work on way 1 starts on 2026-12-25 without waiting for more logs from players.

The shader translator is Ryujinx's already. What differs is how the port hands work to the driver: shader objects and descriptor buffers,
where Ryujinx uses pipelines and descriptor sets, which are known to work on NVIDIA. Two ways, the smaller first:

1. Give `switchport`'s renderer Ryujinx's way of handing over shaders and descriptors, chosen by the card. The rest stays.
2. Put a whole emulated graphics chip under the game. It takes the console's own command lists, so the game's NVN library has to run and the
   console's graphics driver service has to be written, and the port's work above it (preparing shaders, picture size) has to be redone for it.
   Ryujinx's is MIT; the others are GPL and could only be a pinned submodule.

## Progress

- Way 1 is written (switchport `docs/nvn.md`, Four ways to the driver) and chosen on NVIDIA's driver by itself. `SPARKS_SHADER_USE=pipelines` has it on any
  card. On an AMD card both games draw with it as with the other way, and skip no draw.
- The validation layer sees with it what shaders read, and found two things: textures of another kind than the shader reads, corrected
  for both ways, and buffers of whole numbers read as fractions, which Ryujinx does too.
- In 0.3.0, published on 2026-12-26. Left: a player with an NVIDIA card. A new scene may stop for a moment at first, because pipelines are compiled when they are first drawn with.
- The first word of it playing on an NVIDIA card: a player on RecompLauncher finds it as fast there as Ryujinx (passed on by the user, 2026-12-26).
  The user expects that and it is no defect: the shader translator is Ryujinx's, and 0.3.0 hands work to the driver the same way. The version, card and
  system are not known, so issues 0014 and 0020 stay open until a report names them.

- The first report that names a card: the picture of the start of the game is there on a GeForce RTX 4090 under Linux, whose player was asked to try 0.3.0 (issue 0014,
  2026-12-26). Neither a log nor the version came with it. Left: later parts of the game, and any NVIDIA card on Windows.

- The first card on Windows: a GeForce RTX 3080 plays with 0.3.0 (Lexyana82, GitHub issue 4, 2026-12-26). Taken apart there, shader objects fail only together with descriptor buffers
  (issue 0014). So both parts of `pipelines` go around the fault, and one would do.
- Since 2026-12-26 `SPARKS_SHADER_USE=objects-sets` draws with shader objects and descriptor sets on any card, and `objects` means the same on NVIDIA's driver, so the pair that fails is
  never used there. Not in 0.4.0. Both games draw as before with it on a Radeon RX 6700 XT; no NVIDIA card has tried it. `pipelines` stays the default there.
- What it could give a player with an NVIDIA card: no pause for compiling a pipeline when a new scene is first drawn. No such player has complained of those pauses, so it is worth a
  test only by someone who offers one. It becomes the default there only after long sessions on several cards.
