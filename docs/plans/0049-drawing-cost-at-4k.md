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
- Next: which of the engine's compute shaders the work between passes is. re-harness's `frame_cost.py` could not name them, since the port uses shader objects.
