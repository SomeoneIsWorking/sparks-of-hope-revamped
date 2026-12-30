---
id: 0053
title: A title bar stays over the game when openSU starts it on the Ally
status: resolved
symptom: started from its openSU entry on the ROG Ally, the game draws right but with a window's title bar on top
state_items: [S016]
tags: [window, ally]
created: 2026-12-30
updated: 2026-12-31
---

Seen by the user on the ROG Ally some time before 2026-12-30, version not known. Wanted: the game fills the screen.

**Cause:** openSU's Gamescope, which games on the Ally reach over Wayland. It never tells SDL that the window is in full screen, so libdecor keeps the title bar it draws: a test window gets
1920x1032 of 1920x1080. Fedora's own Gamescope shows no bar.

**Fix:** in openSU (its issue 668), where the user wanted it (2026-12-31): Gamescope now says when a window is in full screen. In openSU 0.7.2-1272, on Fedora and the Ally. The game in full
screen under that version on Fedora fills 1920x1080 without a bar; on the Ally itself it was not looked at yet.
