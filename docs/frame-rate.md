# Frame rate

`src/snowdrop/frame_limit.*` owns the rate in both games. `SPARKS_FRAME_LIMIT` sets it at the start (60 when absent, 30 is the console's), and
`/frame-limit?30` changes it in a running game. It writes `g_fps_option_most`, the value of the engine's own `fpslimit` option;
how the engine uses it and keeps time is in `external/decomp/docs/notes/frame-rate.md`. Kingdom Battle's engine does the same at other
addresses (`external/kingdom-battle-decomp/docs/notes/`).

The guest's memory is at the same addresses in the port's process, so a tool can read the clock from `/proc/<pid>/mem` and
compare it with the wall. Other programs' load on the PC shows at once as missed frames, so note it with every measurement.

## Above 60

Not possible yet: a limit above 60 still shows 60. switchport times pictures for a 60 Hz display in two places, `kRefresh` (`nvn/presenter.h`) and
`kRefreshPeriod` (`services/display.cpp`). The engine's clock follows real time, so a faster display needs no interpolation; how the
game behaves with shorter steps is not tried.

Asked for by a player on 2026-12-25 (GitHub issue 2, 120 and 144). Decided by the user that day: the limit stays at 60. What shorter steps do
to physics and to the engine's constants of 1/30 s is unknown and too great a risk, and the user's machines barely reach 60. Frame
generation from outside, such as LSFG or MAKO, is the way to more.
