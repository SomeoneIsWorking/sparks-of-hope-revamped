# Skipping the opening

One press of A or + (or what stands for them on the player's controller or keyboard) ends the warning, the logos and their films before the title.
The games themselves have no such press. `ScriptedController::take_confirm` notices it, whether or not the game reads its controllers yet. A button
held since before the start, such as the one that chose the game, does not count.

## Sparks of Hope

`src/sparks_of_hope/opening.*`. What is shown is a script of the game whose steps are waits (`external/decomp/docs/notes/scripts.md`). After the press:

- the wait that is running ends: its two times are set to 0 while the script's runner holds the lock of its queue;
- every later wait of the opening lasts 0 ms.

Nothing else is touched, so the game loads what it needs in its own order and the title comes when that is done. Until then the last film may still
show. Preparing code and shaders goes on in the background as without a skip. Only waits during the stage "starting" of `life_cycle.*` count.

To check: `tools/run_hidden.py`, `/controller?a=1` during the start, `/state`. On the Fedora PC the main menu comes after 11 s with a press at once and after 35 s
without; also on a first start with nothing prepared, and into a saved file from there.

## Kingdom Battle

`src/kingdom_battle/opening.*`. What is shown is one graph with a page for each part (`external/kingdom-battle-decomp/docs/notes/graphs.md`, The opening),
changed through `GraphNodes` (`graph-nodes.md`). After the press:

- the pages of the warning and of the Snowdrop logo find their timeline stopped, which is what they wait for;
- the page of the Ubisoft film is passed over: the one after it runs in its place.

The first and the last page wait for loading and are left alone. The last shows the game's own picture for some 10 s, in which two to three cores work and
files are read, so that part cannot go.

To check: as above with `SPARKS_TITLE=kingdom-battle` and `/frame`, since `/state` stays "unknown". On the Fedora PC the title comes after 18 s with a press at
once, 20 s with one during the warning and 24 s without.
