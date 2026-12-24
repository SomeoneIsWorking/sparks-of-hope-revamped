# A repair of how battles place objects

In some battles the game places objects in groups of three and never looks at how many are left, so it reads and writes behind the end
of its list (`external/decomp/docs/notes/battle-groups.md`). On the console that memory happened to be harmless; here the game can end.

`repair_battle_groups` (`src/sparks_of_hope/battle_groups.*`) adds the missing checks before the game starts: a group is made only of three objects
that are there, and the way for single objects takes only those that exist. All objects are still placed.

Check: a made-up battle of giants (`tools/scene_save.py`) at 4K, and `SPARKS_WATCH=main+0x2d9b9b4,main+0x2d9b60c`: the first is reached, the second is not.
