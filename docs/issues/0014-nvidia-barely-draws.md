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
