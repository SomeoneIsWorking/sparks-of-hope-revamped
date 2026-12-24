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
- **Buttons** are ASTC 4x4 textures of 128x128, one for each button and one for its grey twin.
- **Menus** are graphs in `moria/ui/graphs/*.muigraph`.
  - *The file*: `ff 'BVM'`, a count and that many strings with their length, then one value. Numbers have a variable length: the top two bits of
    the first byte say how many bytes follow (0, 1, 3, 7), its other six bits are the lowest, and the whole is signed.
  - *A value* starts with a tag: 0 nothing, 1 table (counts of its list and of its pairs), 2 false, 3 true, 4 number, 5 eight bytes, 6 float, 7
    four floats, 8 four numbers, 9 three floats, 0xB two floats, 0xC a pin (node, pin), 0xD string, 0xE file name, 0xF sixteen bytes, 0x10 identity.
  - *In it*: `runner.nodes`; `runner.data`, the wires; `runner.exec.execInfo`, the pins of each node; `variables`.
  - *Loaded* by `graph_load`. At `graph_nodes_made` x19 is the graph, its runner at +0x78. The runner has at +0x30 a list of eight bytes a node, which
    starts with where the node's record is, and their count as 16 bits at -4; at +0x58 the records, each starting with the node's object.
  - *Running*: `graph_run_node` calls the method at 0x78 of the node's table with the node and its pins: addresses from +0x20, the number of
    the node at +0x820, how many pins at +0x822. A value is 0x20 bytes; bit 0 of its last byte says that the content is elsewhere, at the address it starts with.
  - A choice between branches (`MultiSelectExecute`) takes the first for a number out of range.
- **The Options page**: `docs/options-page.md`. Its rows are drawn by one loop over the count of rows, their words picked by the number in the loop.
