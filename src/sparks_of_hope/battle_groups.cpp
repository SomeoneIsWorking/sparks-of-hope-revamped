#include "battle_groups.h"

#include "build.h"

#include "switchport/cpu/arm64_code.h"

#include <main_symbols.hpp>

#include <array>
#include <cstdint>

namespace sparks::sparks_of_hope {

namespace arm64 = switchport::cpu::arm64;

namespace {

/// Three instructions at `place` that go to `target`.
std::array<std::uint32_t, 3> go_to(std::uint64_t place, std::uint64_t target) {
  return {arm64::page_of(16, {place, target}), arm64::add_offset_of(16, target), arm64::jump(16)};
}

/// Three objects are only a group when three are left.
void check_group(switchport::kernel::Process &process, std::uint64_t base) {
  const std::uint64_t choice = base + symbols::main::battle_place_groups_choice;
  const std::uint64_t page = process.add_page();
  const auto together = go_to(page + 0x1C, base + symbols::main::battle_place_groups_together);
  const auto single = go_to(page + 0x28, base + symbols::main::battle_place_groups_single);
  process.write_code(page,
                     std::array{
                         0xB85583A8U, // ldur w8, [x29, #-0xa8]
                         0x71000D1FU, // cmp w8, #3
                         0x54000101U, // b.ne single
                         0xB85103A8U, // ldur w8, [x29, #-0xf0]
                         0x4B180108U, // sub w8, w8, w24
                         0x71000D1FU, // cmp w8, #3
                         0x5400008BU, // b.lt single
                         together[0],
                         together[1],
                         together[2],
                         single[0], // single:
                         single[1],
                         single[2],
                     });
  process.write_code(choice, go_to(choice, page));
}

/// Where the game goes on after it kept an object of a group.
struct Kept {
  std::uint64_t place;
  std::uint64_t next;
  /// How many objects of the group it has kept.
  std::uint32_t count;
};

/// Ends the group when the list has no more objects left.
void check_next(switchport::kernel::Process &process, std::uint64_t base, const Kept &kept) {
  const std::uint64_t page = process.add_page();
  const auto go_on = go_to(page + 0x1C, base + kept.next);
  const auto end = go_to(page + 0x28, base + symbols::main::battle_place_groups_last_kept);
  process.write_code(page,
                     std::array{
                         0xB85103A9U,                     // ldur w9, [x29, #-0xf0]
                         0x4B180129U,                     // sub w9, w9, w24
                         0x7100013FU | kept.count << 10U, // cmp w9, #count
                         0x540000EDU,                     // b.le end
                         0xF85083AAU,                     // ldur x10, [x29, #-0xf8]
                         0x11000509U,                     // add w9, w8, #1
                         0xB81203A9U,                     // stur w9, [x29, #-0xe0]
                         go_on[0],
                         go_on[1],
                         go_on[2],
                         end[0], // end:
                         end[1],
                         end[2],
                     });
  process.write_code(base + kept.place, go_to(base + kept.place, page));
}

} // namespace

void repair_battle_groups(switchport::Game &game) {
  const std::uint64_t base = known_program(game, kBuild).base;
  switchport::kernel::Process &process = game.process();
  check_group(process, base);
  check_next(process,
             base,
             {.place = symbols::main::battle_place_groups_first_kept,
              .next = symbols::main::battle_place_groups_second,
              .count = 1});
  check_next(process,
             base,
             {.place = symbols::main::battle_place_groups_second_kept,
              .next = symbols::main::battle_place_groups_third,
              .count = 2});
}

} // namespace sparks::sparks_of_hope
