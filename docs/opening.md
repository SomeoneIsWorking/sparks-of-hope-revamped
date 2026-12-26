# Skipping the opening

`src/sparks_of_hope/opening.*` ends the warning, the logos and their films before the title of Sparks of Hope at one press of A or + (or what stands for them on
the player's controller or keyboard). The game itself has no such press.

What is shown is a script of the game whose steps are waits (`external/decomp/docs/notes/scripts.md`). After the press:

- the wait that is running ends: its two times are set to 0 while the script's runner holds the lock of its queue;
- every later wait of the opening lasts 0 ms.

Nothing else is touched, so the game loads what it needs in its own order and the title comes when that is done. Until then the last film may still
show. Preparing code and shaders goes on in the background as without a skip. Only waits during the stage "starting" of `life_cycle.*` count.

`ScriptedController::take_confirm` notices the press, whether or not the game reads its controllers yet. A button held since before the start, such as
the one that chose the game, does not count.

To check: `tools/run_hidden.py`, `/controller?a=1` during the start, `/state`. On the Fedora PC the main menu comes after 11 s with a press at once and after 35 s
without; also on a first start with nothing prepared, and into a saved file from there.

Kingdom Battle has no skip from the port.
