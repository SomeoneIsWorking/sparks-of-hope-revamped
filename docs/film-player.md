# Film player

`src/sparks_of_hope/film_player.*` closes a race in Bink, the game's film player, that is described in `external/decomp/docs/notes/films.md`: its file
thread may use a film's mutex before the film has one. On the console the gap is a few dozen instructions; here code is
translated when it first runs, which makes it far longer during the start-up films.

`bink_mutex_try_lock` gets a check in front: a mutex without the mark of `bink_mutex_create` counts as busy, which all callers handle.

To check: jump from `main+0x353306c` to a page that sleeps 300 ms (`mov x0, #0x11e10000`, `svc #0xb`), does the two replaced
instructions and goes back. Without the repair every start then stops at `main+0x3553e2c` during the start-up films (12 of 12 on
the ROG Ally); with it the films play (18 of 18).
