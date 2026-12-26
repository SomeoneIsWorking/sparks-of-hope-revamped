---
id: 0014
title: On an NVIDIA card almost nothing is drawn and the sound is distorted
status: investigating
symptom: the title shows only sky or stars, play shows the grass a hero kicks up on a white ground; the sound of the opening is distorted
state_items: [S004, S009]
tags: [nvidia, graphics, sound, linux]
created: 2026-12-25
updated: 2026-12-26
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

- Every vertex shader declares 8 clip distances and a cull distance, 9 where 8 is the limit, and none of the 70 writes them. The main suspect:
  what is never written is undefined, and a card that clips by it loses whole draws. It fits the screenshot, where the sky shows through
  where scenery should have covered it, so the scenery is not in the depth buffer either, and the menus are gone too.
- 22 compute shaders write to images without a format and do not declare the capability for it. With all such dispatches left out, the scenery
  becomes one flat color with only particles on it, which is what the report describes of play. The title's menus stay, though, so this
  alone does not explain the screenshot.

Both are corrected in the translator (switchport's issue 0020): the validation layer has no complaint about a shader left, and title and
play draw on AMD as before. Nobody here has an NVIDIA card: only the reporter can confirm that it draws there.

The rest of the renderer was read for what an NVIDIA driver could take differently (descriptor sizes and alignments, lifetimes of views,
formats, vertex input, memory types). That and the validation layer gave one more fault: a texture destroyed while it was still being copied
(switchport's issue 0021), also corrected.

0.2.3 on the reporter's GeForce RTX 4090 (Linux, 2026-12-25): the sound is right now and the game files are remembered (issue 0015); the picture is mostly
as before. The log has no lost card. To be tried with 0.3.0, which draws NVIDIA cards with pipelines (plan 0016).

The reporter, asked on 2026-12-26 to try 0.3.0, says the same day that the picture is there now: the title and what follows up to the first story scenes look
right. The answer does not repeat the version and has no log. So one card, a GeForce RTX 4090 on Linux, is known to draw the start of the game, most
likely with `pipelines`, NVIDIA's default since 0.3.0. Later parts of the game are not reported on. Open until a log or a second player confirms it.

Three smaller remarks came with it: shadows at a distance (issue 0025), the edges of the screen (issue 0031) and no way to quit (plan 0032).

## The cause

Found by GitHub user Lexyana82 (GitHub issue 4, 2026-12-26) with 0.3.0 on a GeForce RTX 3080, driver 621.47, Windows 10 build 19045. The published version draws the
title and play right there with `pipelines`. With the two halves of `objects` taken apart:

| Shaders | What they read | Picture |
|---|---|---|
| pipelines | descriptor sets | right |
| pipelines | descriptor buffers | right |
| shader objects | descriptor sets | right |
| shader objects | descriptor buffers | wrong |

A small Vulkan program without game data shows the fault by itself: a uniform texel buffer (RGBA32UI) read in a vertex shader gives zeros, only with shader objects and
descriptor buffers together. NVIDIA's forum has the same for another card and driver (thread 392275). So it is a fault of NVIDIA's driver with that pair, which the port used on
these cards up to 0.2.3. The games read their vertices' places through such buffers, so most of the picture is gone. The measurements are the player's and have not been repeated here,
where nobody has such a card.

Two cards now draw with 0.3.0: this one on Windows and the RTX 4090 on Linux. Not tried: long sessions, later parts of the games, other cards. Open until the reporter of issue 1 has
tried a version after 0.3.0. Left to do: `objects` must never use that pair on NVIDIA's driver (plan 0016).
