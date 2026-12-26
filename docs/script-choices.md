# Joining in where a script chooses

This is Sparks of Hope. Its menus run compiled scripts (the decomp's `docs/notes/settings-menu.md`), and much of what they do hangs on an enum: which
setting a card is, what kind a row of the pause menu is. A value the scripts were not made for finds no wire and does nothing.

`ScriptChoices` (`src/sparks_of_hope/script_choices.*`) owns the two places in the program where that is decided, for every feature of the port:

| The game's node | What an `Enum` can say |
|---|---|
| picks a value by the enum (`EnumMultiSelect`) | `stand_ins`: a place without a wire takes the one of another place. `picked`: look at, or replace, the value picked |
| goes on by one of its outputs (`EnumMultiSelectImpulse`) | `goes_on`: another place to go on at, 0 for nowhere |

An enum is known by the method table of its type in the program. With type 0, `goes_on` sees every such node, which is how the reset of a section is found.
The callbacks run on the game's threads. The features are put together in `src/sparks_of_hope/sparks_of_hope.cpp`.

Used by the port's settings (`docs/settings-menu.md`) and QUIT GAME (`docs/quit-entry.md`).
