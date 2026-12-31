# Sparks of Hope: Revamped

A PC port of two Nintendo Switch games, Mario + Rabbids Sparks of Hope and Mario + Rabbids Kingdom Battle. One of them is enough;
with both there, a screen asks which to play. It runs the original program from the player's own game files, with the console's system and graphics driver replaced by native ones ([switchport](https://github.com/SomeoneIsWorking/switchport)).

This is early work. What works:

- Sparks of Hope: the title, the opening at Peach's Castle, the flight to Beacon Beach and the first battle there, played through
- Kingdom Battle: the title, the opening, chapter 1 of World 1 and the first battle of chapter 2, played through
- controllers and the keyboard
- saves, sound, films

What does not, or is not known yet:

- the rest of both games: later worlds of Sparks of Hope have been started one by one, not played through
- how close Kingdom Battle is to the console: its pictures were judged by eye only
- the add-ons are loaded, but none has been played
- wide screens show black bars
- a place nobody has recorded yet can still stutter a little the first time, while its code and shaders are translated for the PC
- a real Windows PC: one player reports that 0.1.2 runs well on Windows 11 with AMD graphics, another that 0.3.0 plays on Windows 10 with a GeForce RTX 3080; the tests of each version are under Wine
- NVIDIA graphics on Windows: up to 0.2.3 the graphics card stopped answering at the start. Since 0.3.0 the port drives NVIDIA cards in another
  way. One player each on Windows (RTX 3080) and Linux (RTX 4090) confirms that the picture is right
- Intel graphics

[docs/project-state.md](docs/project-state.md) has the exact state.

## Showcase

| | |
|---|---|
| ![Title](docs/screenshots/title.jpg) The title screen | ![Battle](docs/screenshots/battle.jpg) The first battle on Beacon Beach |
| ![Choice](docs/screenshots/chooser.jpg) The choice between the games, with pictures from the player's own files | ![Kingdom Battle](docs/screenshots/kingdom-battle.jpg) A battle in Kingdom Battle |
| ![Settings](docs/screenshots/settings.jpg) The port's settings, in the game's own menu | ![Beach](docs/screenshots/beach.jpg) Beacon Beach |

## Revamped Features

What the port adds to the original game:

- **60 frames a second** instead of 30, or 30 if that is preferred.
- **720p to 4K**: the picture follows the window's size by itself, or keeps the one chosen in the game's own options; the console's picture is 1080p at most, and Kingdom Battle's scenes 900 lines.
- **The right buttons in the game's own hints**: keys at the keyboard, Xbox, PlayStation or Switch pictures with a controller, changed at once with what is
  used, and a choice of which button confirms.
- **Few stutters from the first start on**: the port knows which code and shaders the game needs and prepares them behind the logos, and it
  remembers whatever else a run needed.
- **Keyboard** play, full screen with F11.
- **A window that asks for the game files** and says what is wrong with one that does not fit.
- **Both games in one program**, chosen at the start.
- **Quit Game** in the pause menu, in Kingdom Battle's title and among Sparks of Hope's settings.
- **The logos and films before the title** are skipped with one press.
- **Updates from inside the game**, in its own options.

## Your own files

No game file, key or asset is included; you bring your own copy of the game, its update and your Switch's keys. Three files are needed, and a window asks for them the first time:

| File | Known copy | CRC32 |
|---|---|---|
| Sparks of Hope, XCI or NSP | Game card (World), full size | `8C52BB25` |
| its last update, NSP | 1.6.2225577 (World) | `41C4FA64` |
| or Kingdom Battle, XCI or NSP | Game card (USA, Europe), full size | `799D8D9A` |
| its last update, NSP | 1.9.589692 | `C04FCBEB` |
| `prod.keys` | from your own Switch | every console's differs |

Other copies work too if they hold the same game: a file is judged by what it opens to, not by its name or CRC32. The files
stay where they are and are only read. Add-ons (DLC) that lie beside them are loaded as well; from another folder, choose one of them
in the same window or drop it there, and that folder is remembered. Game files in the
game's options opens that window during the game: for the same game's files, or for the other game's. With both games there, you
choose one of them at each start. To start one directly, for example from an entry of its own in Steam, add `--title sparks-of-hope`
or `--title kingdom-battle` to the launch options (after `%command%`).

## Starting it

A 64-bit PC with a Vulkan graphics card. Downloads are on the [releases](https://github.com/SomeoneIsWorking/sparks-of-hope-revamped/releases) page.
Both keep themselves up to date from the game's own options, under Updates.

**Windows 10 or 11:** unpack `Sparks_of_Hope_Revamped-windows-x86_64.zip` into a folder of its own and start
`Sparks of Hope Revamped.exe`. Windows may warn about an unknown publisher; "More info", "Run anyway" starts it.

**Linux** with glibc 2.35 or newer (Ubuntu 22.04 and later): allow
`Sparks_of_Hope_Revamped-x86_64.AppImage` to run (`chmod +x`, or the file's properties) and start it. On Linux it is much faster
than the Windows version under Wine or Proton.

From source, on Linux: `./run.sh` in a clone builds what is needed and starts the game; a missing build tool is named with the command
that installs it.

Saves are kept in `~/.config/sparks-of-hope-revamped/saves` (those of Kingdom Battle in `kingdom-battle/saves` beside it), the last run's log in `~/.local/state/sparks-of-hope-revamped`.
The folder `history` beside the saves remembers which code and shaders were needed, so that the next start prepares them in advance. It
can be deleted at any time.
On Windows they are in `%APPDATA%\sparks-of-hope-revamped\saves` and `%LOCALAPPDATA%\sparks-of-hope-revamped\state`.

## Controls

A controller works by the place of its buttons, as on the Switch: on an Xbox controller B confirms and A goes back, Menu is
Plus and View is Minus; on a PlayStation one circle confirms and cross goes back, Options is Plus and Create or Share is Minus.
The game shows the pictures of the controller in use, and keys while the keyboard is used. Settings, Controls can make the
bottom button confirm and keep the pictures to Xbox, PlayStation, Switch or keyboard ones. Settings, Interface has the language, full screen, 30 or 60 frames a second and the resolution, that of the window or from 720p
to 4K, and FSR upscaling, which draws the scene smaller for more speed and keeps the interface sharp. Kingdom Battle has these under Options in its pause menu, and its language in the title's menu. The keyboard:

| Keys | Button | Keys | Button |
|---|---|---|---|
| Enter, Space | A | Left Shift | ZL |
| Esc, Backspace | B | Left Ctrl | ZR |
| F | X | Tab | Plus |
| R | Y | M | Minus |
| Q, E | L, R | Arrows | D-pad |
| W A S D | Left stick | I J K L | Right stick |
| C, V | Stick clicks | F11, Alt+Enter | Full screen |

## Licence

This repository's code is MIT. Built with AI assistance (Claude and other LLMs).

The button pictures are from [Input Prompts](https://kenney.nl/assets/input-prompts) by [Kenney](https://www.kenney.nl) (CC0).

This project is not affiliated with Nintendo or Ubisoft. Mario + Rabbids and its games belong to their owners.
