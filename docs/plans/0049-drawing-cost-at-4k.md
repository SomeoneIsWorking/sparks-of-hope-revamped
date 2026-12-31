---
id: 0049
title: Less work for the graphics card at every resolution, 4K above all
status: in-progress
created: 2026-12-30
---

The user's wish (2026-12-30): what a pixel costs at 4K is worth work beside FSR (plan 0046), judged by the time of each pass.

- Where a picture's time goes on the RX 6700 XT (`scene-big`, 4K, Upscaling Off, 8.5 million of the card's cycles): the scene's colour passes 2.4, work between passes 1.6, passes for
  depth alone 1.3, material 0.8, the final picture with the interface 0.8, shadows 0.4.
- Tried and left out: a list of the formats an image is read in, so that Mesa's driver compresses colour targets on cards like this one and the Steam Deck's. One pair of starts: 8.53 without,
  8.59 with. Clears get cheaper (0.22), work between passes dearer (0.34). A second pair was disturbed by other work. Not measured on a Steam Deck, whose memory is slower. It also
  needs more than the sRGB twin in the list: the engine reads Vulkan's formats 43, 64 and 122 as one another, and 70 and 76.
- The compute shaders (2026-12-31, same scene at 4K, RX 6700 XT): drawing with `SPARKS_SHADER_USE=pipelines`, re-harness's `frame_cost.py run --program sparks-of-hope` names them.
  Fourteen take 1.2 of 9.2 ms a picture, at a third of the card's highest clock (862 MHz); the dearest, `41ec38e74add91a6`, takes 0.23. None is worth replacing by itself.
  The scene's main colour pass takes 3.0, the final picture 1.0, depth alone 0.9, material 0.9.
- Between the passes (2026-12-31, same scene, `frame_cost.py run --set copies=1`, 12.6 ms of work at 685 MHz): 0.39 are four copies of whole pictures the game itself asks for, 0.49 the
  87 barriers, 0.12 the picture's way to the window. All of it is 8% of the card's work, and the barriers that could go are a part of the 0.49.
- So no single pass, shader or copy is left whose removal a player would notice: a third is the scene's own shading, which only fewer pixels lower (Upscaling, plan 0046).
