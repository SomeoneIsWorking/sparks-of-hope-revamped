---
id: 0042
title: The resolution follows the window by itself
status: in-progress
created: 2026-12-29
---

The user's rule for all ports (2026-12-29): the resolution has a choice Automatic, and it is the default. The picture then has the size of the window in
real pixels, and follows it at once: resized, full screen, another display, another display scale. With an upscaler on, its output has the window's
size and the game draws at the size the chosen quality needs for it. A size the player chose stays.

For the release after the coming one, unless it is ready before.

Today the choices are fixed, 720p to 4K, 1080p by default, and changed at once (`docs/picture-size.md`). The engine takes a size that is 16 to 9 and has 720 to 2160 lines,
so Automatic has the lines of the largest such picture that fits the window. There is no upscaler of the port's own.

## Progress

- 2026-12-29: built and looked at in Sparks of Hope. 1700x1000 gives 1700x956, 1366x768 the same, 1920x1200 1080 lines, 1280x800 and 1002x611 720 lines, 3840x2160 the same;
  each change takes about 0.2 s and also works during the logos. A saved 4K stays 4K, and the fifth choice fits the settings list.
  - 2026-12-30: Kingdom Battle seen right at 1280x720, 1700x1000, 1280x800 and 2560x1440. To look at: full screen on and off in a real window.
