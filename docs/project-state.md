# Project state

Current focus: S001.

## Comparison baseline

The original game, update 1.6.2225577, on a Switch in docked mode.

| ID | Capability | State | Depends on | Goals | Evidence or gap |
|---|---|---|---|---|---|
| S001 | The game loads from the player's files and reaches its first draw | partial | none | G001 | Starts its graphics and sound; its sound thread then spins and nothing is drawn (switchport issue 0001) |
| S002 | Title screen with correct colours | missing | S001 | G001 | |
| S003 | Peach's Castle opening, walking around | missing | S002 | G001 | |
| S004 | First battle | missing | S003 | G001 | |
| S005 | Sound | missing | S001 | G001 | |
| S006 | Saves | missing | S001 | G001 | |
| S007 | DLC | missing | S003 | G001 | |
| S008 | 60 fps | missing | S003 | G002 | |
| S009 | Higher resolution and wide screen | missing | S003 | G002 | |
| S010 | Xbox prompts on an Xbox pad | missing | S002 | G002 | |
| S011 | The port's options in the game's own menus | missing | S002 | G002 | |
| S012 | 60 fps on the ROG Ally | missing | S008 | G003 | |
| S013 | The Switch runtime is a separate shared repository | verified | none | G004 | `external/switchport` |
