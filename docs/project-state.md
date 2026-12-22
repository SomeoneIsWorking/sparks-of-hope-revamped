# Project state

Current focus: S002.

## Comparison baseline

The original game, update 1.6.2225577, on a Switch in docked mode.

| ID | Capability | State | Depends on | Goals | Evidence or gap |
|---|---|---|---|---|---|
| S001 | The game loads from the player's files and reaches its first draw | verified | none | G001 | Warning screen, `tools/run_hidden.py --seconds 60` and `/frame` |
| S002 | Title screen with correct colours | partial | S001 | G001 | The title room is drawn, with white surfaces and missing textures: switchport issues 0003 to 0005 |
| S003 | Peach's Castle opening, walking around | missing | S002 | Title screen with correct colours | partial | S001 | G001 | The title room is drawn, with white surfaces and missing textures: switchport issues 0003 to 0005 |
| S004 | First battle | missing | S003 | G001 | |
| S005 | Sound | missing | S001 | The game loads from the player's files and reaches its first draw | verified | none | G001 | Warning screen, `tools/run_hidden.py --seconds 60` and `/frame` |
| S006 | Saves | missing | S001 | The game loads from the player's files and reaches its first draw | verified | none | G001 | Warning screen, `tools/run_hidden.py --seconds 60` and `/frame` |
| S007 | DLC | missing | S003 | G001 | |
| S008 | 60 fps | missing | S003 | G002 | |
| S009 | Higher resolution and wide screen | missing | S003 | G002 | |
| S010 | Xbox prompts on an Xbox pad | missing | S002 | Title screen with correct colours | partial | S001 | G001 | The title room is drawn, with white surfaces and missing textures: switchport issues 0003 to 0005 |
| S011 | The port's options in the game's own menus | missing | S002 | Title screen with correct colours | partial | S001 | G001 | The title room is drawn, with white surfaces and missing textures: switchport issues 0003 to 0005 |
| S012 | 60 fps on the ROG Ally | missing | S008 | G003 | |
| S013 | The Switch runtime is a separate shared repository | verified | none | G004 | `external/switchport` |
