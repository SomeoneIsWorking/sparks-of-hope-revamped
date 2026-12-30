# Loading the interface

`src/sparks_of_hope/interface_loading.*` closes a race that is described in `external/decomp/docs/notes/interface.md`: the game's menus are handed to loading threads before the type
`UI:Root`, which they need, is registered. On the console the gap is short; here code is translated when it first runs, which makes it far longer.

The repair moves the call that registers the type ahead of the loading and everything between one instruction later. It works on the program's own instructions, so no page of code is added.

To check: a sleep of 300 ms at the start of `ui_root_register`. Without the repair every start then stops at `main+0xe7878`; with it all go on.
