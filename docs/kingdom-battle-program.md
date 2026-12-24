# What is known of Kingdom Battle's program

Update 1.9.589692, title 010067300059A000. Kept here until the game has a decomp repository of its own (plan 0007).

| Module | Build | What it is |
|---|---|---|
| `main` | 3b39e0c06b8841f1baf0ea4d54286bfe | The game, on a Snowdrop of 2014 to 2018 |
| `subsdk0` | 3758eb95355911f578cd54846e006a5a | The console's shader compiler, `glslc` |
| `sdk` | 9de92bad67c4150268943ab4843ace65 | The system library, 4.4.0; its NVN is 4.4.0 too |

- **Data** lies in `moria/sdf/nx/data`, with the table `sdf.sdftoc`. The console's name for the program is `RKB`, its folder `moria`.
- **Options** of the command line in the program: `fpslimit` and `nofpslimit`, as in Sparks of Hope.
- **Addresses** are in `config/symbols/kingdom_battle.txt`.
- **Frame rate**: as in Sparks of Hope (`external/decomp/docs/notes/frame-rate.md`). `application_run_frame` clears the least and most rate
  and asks for `g_fps_setting_most` with priority 0, then for the two options with priority 1; `swapchain_present` turns the result into
  an interval of 1 above 30 and 2 otherwise. The game's modes ask for a least rate of 30 and no most. A graphics setting of the game knows
  30, 60 and 120, and nothing seen so far changes it.
- **Clock**: `timer_begin_frame` takes the mean of the last seven measured frames as its step, as in Sparks of Hope. 1/30 s is a constant in four
  places: two default steps and two waits on summed time.
- **Picture size**: `display_create` makes a swapchain of 1920x1080 and gives it 1280x720 as a second size for the console in the hand.
  `graphics_for_dock` draws the scenes at 5/6 of that, `graphics_for_hand` too; the option `720p` makes everything 1280x720 and the part 1.
- **Graphics memory** comes from the same table of heaps as in Sparks of Hope: 768 MB of textures, 300 MB of render targets.
- **Window**: two pictures of 1920x1080, a new one at each refresh.
- **Films** are Bink; the first is `IntroBinkVideo`.
- **Services** it is refused and goes on without: five that its own rights do not name.
- **Sound**: a renderer of revision 4 with 32 voices, and an output of its own beside it.
