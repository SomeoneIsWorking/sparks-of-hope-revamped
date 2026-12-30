# What to translate in advance

`data/needed` tells the port what runs of the game needed, so that a player's first start does not wait for it (plan 0011):

- `code`: where the blocks of the game's code start that were reached, in the order they were first needed.
- `shaders`: the hash of each shader that was drawn with, and the state and kinds of textures it was drawn with.
- `pipelines`: which of those shaders were drawn with together, and into what. Only for the ways to draw that have pipelines, as on NVIDIA cards.

All are addresses, hashes and state. They hold no code and no data of the game, and are of use only with the version they were made from,
1.6.2225577; for another one the port leaves them alone. The formats and what happens with them: switchport `docs/translation.md`.

These are of Sparks of Hope. Another title's go in a folder of its own below, named as in `src/title.h`.
Kingdom Battle's (update 1.9.589692) are in `data/needed/kingdom-battle`.

The build puts them into `needed` beside the program, and so do the packages.

## Adding runs

Pipelines are only written down by runs with `SPARKS_SHADER_USE=pipelines`.

Each run adds to the folder `history` beside its saves what the lists did not have. To merge such folders into the lists:

    cmake --build build/agent --target switchport_merge_history
    build/agent/switchport/switchport_merge_history build/merged data/needed <history folder>...

It prints what each folder added. Then the files of `build/merged` take the place of those in `data/needed`. For Kingdom Battle the
folder is `data/needed/kingdom-battle`, and only histories of that game go in.
