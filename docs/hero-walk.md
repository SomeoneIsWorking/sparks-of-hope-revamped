# Steady walks of the heroes

The game picks a hero's walk or run from the speed of a single step, without a margin (`external/decomp/docs/notes/walking-on-slopes.md`). At 60 pictures a second the speed of
the heroes who follow goes up and down from step to step. Where a slope slows Rabbid Peach to the limit between the two, her animation changed at every step.

`HeroWalk` (`src/sparks_of_hope/hero_walk.*`) puts the mean of the last two steps in the speed's place at the three points where the program chooses. Two steps at 60 last as long as
one on the console. At a limit of 30 or below nothing changes. It remembers each hero's last speed itself: the program has a history too, but wipes it whenever a follower's wished
speed drops, which at 60 is every other step.

Check: `SPARKS_WATCH=main+0x2535b20,main+0x2535be8` in the castle's garden, up a hill: s8 falls evenly for each hero, and the name changes once.
