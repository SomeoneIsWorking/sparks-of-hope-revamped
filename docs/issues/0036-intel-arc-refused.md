---
id: 0036
title: An Intel Arc card is refused
status: investigating
symptom: ends 8 s after the start with "the graphics driver lacks what the port draws with: update it"
state_items: [S020]
tags: [intel, windows, graphics]
created: 2026-12-29
updated: 2026-12-29
---

GitHub issue 7 (0.4.0, Windows 11, Intel Arc B390, driver 101.9261, the newest). The driver has every extension that is looked for, so a feature within one is missing. The message
does not say which.

**Fix** (switchport issue 0031): pipelines hold what no Intel Arc driver for Windows can set while drawing, and the message names what a refused card lacks. No such card is here to try.

In 0.5.0 (2026-12-29).
