---
id: 0001
title: A PC port of Sparks of Hope on a shared Switch runtime
status: in-progress
created: 2026-12-22
---

Asked for on 2026-12-22 (Fedora PC). No PC port of the game exists, so the user wants one of their
own. Existing Switch ports are there to learn from, and emulator parts are acceptable as building
blocks, the way the Wind Waker HD port was built. Generated-C ports are disliked: the CPU side runs
the original binary through a dynarec.

The same day the user warned that the picture faults seen in the Eden and Kenji-NX forks were never
solved, so those forks are evidence of what was seen, not a base to trust.

## Milestones

Each one is shown with frames from the running product.

1. The game loads and reaches its first draw.
2. The title screen, with correct colours.
3. The opening at Peach's Castle, walking around.
4. The first battle.
5. 60 fps, Xbox prompts, and the port's own options inside the game's look.

## Buttons

Relayed through the coordinator on 2026-12-23: the hints on screen show Xbox pictures. Whether A and B keep their Switch
positions or follow the letters is the player's choice, so the layout is a setting; its default is asked of the user once the
game is playable.

## Progress

Milestones 1 to 4 are shown. Next come the window, controller, keyboard and sound on the Fedora PC, then milestone 5.
