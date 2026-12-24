# Project goals

## G001 — Sparks of Hope as a real PC game

Mario + Rabbids Sparks of Hope (Switch, title 0100317013770000, update 1.6.2225577, with its DLC)
plays from start to finish on a PC, from the player's own files, with correct pictures and sound.

- Success: a new game goes from the title screen through the campaign and DLC without a fault the
  original does not have.
- The game's own code runs through a dynamic recompiler. No C or C++ generated from the game.
- Non-goal: Switch online services.

## G002 — Better than the original, inside the game's own look

60 fps, higher resolutions and wide screens, Xbox prompts on an Xbox pad, and the port's options in
the game's own menus.

- Success: no overlay menu, no Switch-only button picture on another pad, and no option that asks
  for a restart unless nothing else can work.

## G003 — Handheld PCs

The ROG Ally plays it at 60 fps.

## G006 — Not slower than a static recompilation

Running the original program through a dynamic recompiler costs the player nothing they would notice against code translated ahead of
time: neither in the first minutes nor in heavy scenes.

- Success: a second start has no stutter from translating code or building shaders, and heavy scenes are limited by the game's own work.

## G004 — A Switch runtime other titles can use

Everything that is not about this title lives in a shared, permissively licensed runtime, so a second
Switch game starts from it.

## G005 — Kingdom Battle too

Mario + Rabbids Kingdom Battle plays from the player's own files in the same project, with settings for frame rate and resolution.

## Constraints

- No game file, key, extracted asset or raw decompiler output enters git or leaves the machine.
- The repositories stay MIT. GPL or MPL code may be a pinned submodule, never copied in.
