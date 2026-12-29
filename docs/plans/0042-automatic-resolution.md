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

- 2026-12-29: written, neither built nor tried: `src/picture_lines.*` follows the window, Automatic is the first choice and the default, and `/window?2560x1440` resizes the window of a
  hidden run. To look at: both games at odd sizes such as 1700x1000, a change during the logos and in a battle, full screen on and off, and room for the fifth choice in the
  settings list of Sparks of Hope.
