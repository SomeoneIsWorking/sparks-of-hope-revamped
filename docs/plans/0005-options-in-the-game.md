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
- They act at once and are kept across restarts, with one owner in `src/player_options.*`. Maintainer switches stay out.

## Progress

- Done, seen in hidden runs on Fedora and the ROG Ally: under Interface full screen, frame rate and resolution, under Controls the
  pictures of buttons and the confirm button. They change, play the sound of a change and are kept over a restart
  (`docs/settings-menu.md`). The game's Reset sets them back, a section at a time. The game has its own volumes; the port adds none.
- Choosing the game files again is a card under Interface; the window that asks comes at the next start (`docs/game-files.md`).
- Left to look at: full screen in a real window, a mouse.
- The keys of the keyboard have no pictures; the keyboard sees Xbox ones.
