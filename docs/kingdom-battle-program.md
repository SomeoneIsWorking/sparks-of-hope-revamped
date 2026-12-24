# What is known of Kingdom Battle's program

Update 1.9.589692, title 010067300059A000. Kept here until the game has a decomp repository of its own (plan 0007).

| Module | Build | What it is |
|---|---|---|
| `main` | 3b39e0c06b8841f1baf0ea4d54286bfe | The game, on a Snowdrop of 2014 to 2018 |
| `subsdk0` | 3758eb95355911f578cd54846e006a5a | The console's shader compiler, `glslc` |
| `sdk` | 9de92bad67c4150268943ab4843ace65 | The system library, 4.4.0; its NVN is 4.4.0 too |

- **Data** lies in `moria/sdf/nx/data`, with the table `sdf.sdftoc`. The console's name for the program is `RKB`, its folder `moria`.
- **Options** of the command line in the program: `fpslimit` and `nofpslimit`, as in Sparks of Hope.
- **Window**: two pictures of 1920x1080, a new one at each refresh.
- **Films** are Bink; the first is `IntroBinkVideo`.
- **Services** it is refused and goes on without: five that its own rights do not name.
- **Sound**: a renderer of revision 4 with 32 voices, and an output of its own beside it.
