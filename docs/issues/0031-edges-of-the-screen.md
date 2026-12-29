---
id: 0031
title: Things and interface parts at the far left and right behave oddly
status: resolved
symptom: at the far left and right of the screen some things and parts of the interface look or move wrong, as if meant for 4:3 and stretched to 16:9
state_items: [S003, S009]
tags: [graphics, interface]
created: 2026-12-26
updated: 2026-12-29
---

A player's remark on GitHub issue 1 on 2026-12-26 (GeForce RTX 4090, Linux, asked to try 0.3.0). It names no scene, game or screen shape, and the picture
that came with it was not opened.

Looked at on Fedora with an AMD card on 2026-12-26, 3840x2160 and 16:9, edges against the middle, also with `pipelines`, the way NVIDIA cards draw:

- Sparks of Hope: title, choice of game, file menu, the first story scenes, the castle standing, turning and walking.
- Kingdom Battle: title, main menu, file select, the opening film, World 1-1 with the camera moving, a battle, the pause menu.

On main nothing at the edges is stretched, cut off or late, and the interface is whole. The picture keeps its shape in any window; what is left over is black.

0.3.0 by the castle differs: far shadows are missing, and pieces of a tower's shadow come and go at the right edge as the camera turns. That is issue 0025, corrected
on main, and may be what was seen. Nothing explains the remark about the interface.

To ask the player once a version with the correction is out: whether it is still there, in which game and scene, and the screen's shape and resolution.

Explained on 2026-12-27: speech bubbles are cut above 1080p, issue 0034. The player's screen has 1440 lines. Goes on there.
