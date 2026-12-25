---
id: 0014
title: On an NVIDIA card almost nothing is drawn and the sound is distorted
status: investigating
symptom: the title shows only sky or stars, play shows the grass a hero kicks up on a white ground; the sound of the opening is distorted
state_items: [S004, S009]
tags: [nvidia, graphics, sound, linux]
created: 2026-12-25
updated: 2026-12-25
---

Reported on GitHub as issue 1 on 2026-12-25, passed on by the user: version 0.1.2 on CachyOS, GeForce RTX 4090, a DualSense Edge. The first
report from an NVIDIA card. The game version is the right one, 1.6.2225577, and code and shaders were prepared (978,854 blocks in 1.5 s).
The log has no error of the graphics driver.

The reporter's update file has another CRC32 than the README's. The port judged its content to be the same version, so that is no cause;
the README's table is easily read as if it had to match.

## Ruled out

- How the program's memory is shared: `placed`, the same as with AMD on Linux.

## Sound

Resolved in switchport `f687464` (its issue 0018), on any graphics card: 20 ms were kept ready, and a device that takes 1024 samples at once
ran dry 47 times a second. A test without the game shows it before and not after.

## Pictures, a likely cause

`nvn/bindings.cpp:describe_storage` binds a storage buffer at the card's alignment below its address and counts on the shader to add the rest,
but `managed/shaders/Translation.cs` never told the translator so. AMD's alignment is 4 bytes and leaves no rest; NVIDIA's is 16. The software
renderer llvmpipe has 16 too, which makes it a test without an NVIDIA card. Its run is waiting for the queue.

The fix is in switchport `e6d2293` (its issue 0019).

The reporter's screenshot, later on the same day: 60 pictures a second, a blue sky with its bright particles, and none of the scenery.
The same report has the port asking for the files at each start, issue 0015.

## Not the storage buffers

llvmpipe, with the same alignment of 16, draws the title right with and without that fix, so it is not what hides the title on NVIDIA.

Vulkan's validation layer, run for the first time, has two complaints about the translated shaders at the title:

- 22 compute shaders write to images without a format and do not declare the capability for it. A driver that drops these writes would lose what
  compute shaders light and put together, and keep the sky and particles: the main suspect.
- Every vertex shader declares 9 clip and cull distances, one more than the limit of 8.
