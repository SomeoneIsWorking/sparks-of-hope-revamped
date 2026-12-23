---
id: 0005
title: The port's settings inside the game's own options
status: in-progress
created: 2026-12-23
---

Asked for on 2026-12-23 (Fedora): the port should have settings such as resolution and frame rate, placed inside the game's own
menus, and have them before its first release (plan 0006).

## Design

- A page or entries in the game's options menu, in its look, reached from the title screen and the pause menu by pad, keyboard and
  mouse. No overlay. If the menu cannot take entries, the reason is read out of its code and another place is proposed first.
- Only settings that do something, in plain words: window or full screen, frame rate, button pictures (automatic, Xbox, Switch),
  which button confirms, volume if the game has none, choosing the game files again. Resolution (S009) if it proves modest.
- They act at once and are kept across restarts, with one owner in `src/config.*`. Maintainer switches stay out.

## Progress

- The settings screen is made from a readable list in the game's data, each entry with its title, choices and descriptions, and every
  button picture is in one texture (`external/decomp/docs/notes/settings-menu.md`). So the port can hand the game a longer list, made
  at run time from the player's own file. The game has its own volumes; the port adds none.
- Next: whether the program accepts entries it does not know, and where it keeps their values.
- Today a window or full screen (F11) and the frame limit exist, as start-up switches only.
