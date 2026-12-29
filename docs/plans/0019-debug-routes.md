---
id: 0019
title: Tools reach a place in the game directly instead of pressing buttons
status: in-progress
created: 2026-12-25
---

The user pointed out on 2026-12-25 that this kind of work needs probes built into the port (`dynamic-scan`). Until now tools walk from the
title screen with timed button presses, which takes minutes for each run and fails without notice when a press comes too early.

1. A save of Sparks of Hope can already start in any world or battle (82561a0). Missing are control channel commands that load a saved file,
   open the settings page and enter a battle through the game's own functions, for both games.
2. `/state` names the screen the game is on, so a tool waits for it and never for a time.
3. At the end of a run the port lists what it could not do: calls that are not implemented, draws left out, pictures that came late, each with
   a count and its place.
4. One command goes through all routes and collects those lists.

The games are not played through to find faults (the user, 2026-12-25): each place is started directly, looked at for a few seconds, and left.

The user does not want tests made of scripted button presses (2026-12-29). So none is written any more: what a tool needs done gets a command of the
control channel. No exceptions (2026-12-30): nothing simulates a press, touch or pointer move, checks of the input included. The pad of SDL's and
`/controller` are gone; the opening is skipped with `/skip-opening`. Kingdom Battle still has no command that opens a saved file. That day two checks of an update missed their card, as the settings
page had changed since the script was written.

## Progress

- 2026-12-26, Sparks of Hope: `/state` says starting, opening the main menu, main menu, loading, playing or leaving (`src/sparks_of_hope/life_cycle.*`),
  and `/start-file?0` goes from the title into a saved file without a button. A hidden run stood in a battle 50 s after its start. With
  `tools/scene_save.py` that reaches any world or battle.
- `SPARKS_ARGUMENTS` gives a game's program a command line (switchport), for the switches its makers left in it.
- 2026-12-29: `/update` and `/update?next` do the steps of the "Updates" card, and `tools/check_update.py` checks a package with them.
- Left: the settings page, the same for Kingdom Battle, the list at the end of a run, one command for all places.
