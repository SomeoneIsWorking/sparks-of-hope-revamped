# Sparks of Hope: Revamped

A PC port of Mario + Rabbids Sparks of Hope for Nintendo Switch. It runs the original program from the player's own
game files, with the console's system and graphics driver replaced by native ones ([switchport](https://github.com/SomeoneIsWorking/switchport)).

Early work: the opening at Peach's Castle, the flight to Beacon Beach and the first battle there have been played
through, at 60 frames a second. Of what follows only single places and battles have been looked at. [docs/project-state.md](docs/project-state.md) has the exact state.

## Starting it

Linux with a Vulkan graphics card. No game file, key or asset is included: a copy of the game (XCI or NSP) with update
1.6 and the console's own `prod.keys` are needed.

1. Write the two folders into a file named `.env` in this folder:

   ```
   SPARKS_GAME_FOLDER=/path/to/the/game/files
   SPARKS_KEY_FOLDER=/path/to/the/keys
   ```
2. Run `./run.sh`. It builds what is needed and starts the game; a missing build tool is named with the command that
   installs it.

Saves are kept in `~/.config/sparks-of-hope-revamped/saves`, the last run's log in `~/.local/state/sparks-of-hope-revamped`.

## Controls

A controller works by the place of its buttons, as on the Switch: on an Xbox controller B confirms and A goes back, Menu is
Plus and View is Minus. The game shows Xbox pictures for them. Settings, Controls can make the bottom button confirm and
show Switch pictures instead. Settings, Interface has full screen, 30 or 60 frames a second and the resolution, from 720p
to 4K. The keyboard:

| Keys | Button | Keys | Button |
|---|---|---|---|
| Enter, Space | A | Left Shift | ZL |
| Backspace, Esc | B | Left Ctrl | ZR |
| F | X | Tab | Plus |
| R | Y | M | Minus |
| Q, E | L, R | Arrows | D-pad |
| W A S D | Left stick | I J K L | Right stick |
| C, V | Stick clicks | F11, Alt+Enter | Full screen |

This repository's code is MIT. Built with AI assistance (Claude and other LLMs). Not affiliated with Nintendo or Ubisoft.
