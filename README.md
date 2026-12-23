# Sparks of Hope: Revamped

A PC port of Mario + Rabbids Sparks of Hope for Nintendo Switch. It runs the original program from the player's own
game files, with the console's system and graphics driver replaced by native ones ([switchport](https://github.com/SomeoneIsWorking/switchport)).

Early work, and no release yet: it is built from source.

What works:

- the title, the opening at Peach's Castle, the flight to Beacon Beach and the first battle there, played through
- 60 frames a second instead of 30, and 720p to 4K, chosen in the game's own settings
- Xbox controllers with Xbox pictures in the game, and the keyboard
- saves, sound, films

What does not, or is not known yet:

- the rest of the game: later worlds and battles have been started one by one, not played through
- the add-ons are loaded, but none has been played
- wide screens show black bars
- other systems than Linux on a 64-bit PC; it has run on two machines, both with AMD graphics

[docs/project-state.md](docs/project-state.md) has the exact state.

## Your own files

No game file, key or asset is included; you bring your own copy of the game, its update and your Switch's keys. Three files are needed, and a window asks for them the first time:

| File | Known copy | CRC32 |
|---|---|---|
| The game, XCI or NSP | Game card (World), full size | `8C52BB25` |
| Its last update, NSP | 1.6.2225577 (World) | `41C4FA64` |
| `prod.keys` | from your own Switch | every console's differs |

Other copies work too if they hold the same game: a file is judged by what it opens to, not by its name or CRC32. The files
stay where they are and are only read. Add-ons that lie beside them are loaded as well. Settings, Interface, Game files asks
for the three again at the next start.

## Starting it

Linux on a 64-bit PC with a Vulkan graphics card. `./run.sh` builds what is needed and starts the game; a missing build tool is
named with the command that installs it.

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

## Licence

This repository's code is MIT. Built with AI assistance (Claude and other LLMs).

This project is not affiliated with Nintendo or Ubisoft. Mario + Rabbids and Sparks of Hope belong to their owners.
