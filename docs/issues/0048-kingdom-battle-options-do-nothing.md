---
id: 0048
title: Nothing on Kingdom Battle's Options page can be changed
status: resolved
symptom: In the pause menu's Options, left and right change no row, the game's own Camera X-Axis and Vibration Feature included, and confirm leaves a darkened picture without a menu until Plus is pressed
state_items: [S016]
tags: [kingdom-battle, menu]
created: 2026-12-30
updated: 2026-12-30
---

Seen on 2026-12-30 on Fedora with `scratch/kingdom-battle`, before the first battle: Plus, Options, then a press to a side in any row. The same in d85f509.

**Cause.** The game takes the last but one row of the first page to be Options (`EntriesNumber` less 1, node 783 of `pause_menu_manager`, 863 of the add-on's), and the
page takes presses only when that row was chosen. QUIT GAME, a row more since 3e18057, made it Quit to Main Menu. All versions from that commit to 0.5.0 have it.

**Fix.** `QuitRows::find_options_row` takes the port's row off again. All rows change, confirm leads back to the menu, and both rows for quitting ask their question. The
add-on's menu has the same change, not looked at.
