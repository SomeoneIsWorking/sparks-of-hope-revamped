# Sparks of Hope: Revamped

A PC port of Mario + Rabbids Sparks of Hope for Nintendo Switch. It runs the original program from the player's own
game files, with the console's system and graphics driver replaced by native ones ([switchport](https://github.com/SomeoneIsWorking/switchport)).

Early work: the opening at Peach's Castle, the flight to Beacon Beach and the first battle there have been played
through, at 30 frames a second. Nothing after that has been tried. [docs/project-state.md](docs/project-state.md) has the exact state.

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

A controller works by its button names: A is A, B is B, Start is Plus and Back is Minus. The keyboard:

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
