#include "script_choices.h"

#include "build.h"
#include "snowdrop/guest_value.h"

#include "switchport/cpu/arm64_code.h"

#include <main_symbols.hpp>

#include <array>
#include <span>
#include <utility>

namespace sparks::sparks_of_hope {

namespace arm64 = switchport::cpu::arm64;
using snowdrop::read_guest;

namespace {

/// The input of the first place in a node that picks.
inline constexpr std::uint32_t kFirstInput = 2;
/// Of a node: its enum's type.
inline constexpr std::uint64_t kNodeType = 0x28;
/// Where the picking code keeps the chosen place on the stack.
inline constexpr std::uint64_t kKeptPlace = 8;

/// Code for w8 = the input of `as` when w0 is from `first` to `last`.
std::array<std::uint32_t, 4> stand_in(const ScriptChoices::StandIn &places) {
  return {
      0x51000009U | places.first << 10U,                 // sub w9, w0, #first
      0x7100013FU | (places.last - places.first) << 10U, // cmp w9, #count
      0x52800009U | (places.as + kFirstInput) << 5U,     // mov w9, #input
      0x1A889128U,                                       // csel w8, w9, w8, ls
  };
}

} // namespace

ScriptChoices::ScriptChoices(switchport::Game &game, std::vector<Enum> enums) : enums_(std::move(enums)) {
  const std::uint64_t base = known_program(game, kBuild).base;
  join_picking(game.process(), base);
  join_going_on(game.process(), base);
}

void ScriptChoices::join_picking(switchport::kernel::Process &process, std::uint64_t base) {
  const std::uint64_t place = base + symbols::main::script_enum_select_pick;
  const std::uint64_t copy = base + symbols::main::script_copy_value;
  const std::uint64_t back = base + symbols::main::script_enum_select_return;
  const std::uint64_t page = process.add_page();

  std::uint64_t at = page;
  const auto write = [&](std::span<const std::uint32_t> code) {
    process.write_code(at, code);
    at += code.size_bytes();
  };
  // Every node of this kind in every script runs through here, so other enums only cost the comparisons.
  write(std::array{
      0xB9000BE0U, // str w0, [sp, #kKeptPlace]
      0xF9401689U, // ldr x9, [x20, #kNodeType]
      0xF9400129U, // ldr x9, [x9]
  });
  // Without a wired input it goes on `after` instructions later.
  const auto pick_value = [&](std::uint32_t after) {
    write(std::array{
        0x8B284E68U,                     // add x8, x19, w8, uxtw #3
        0xF9401101U,                     // ldr x1, [x8, #0x20]
        0xB4000001U | (5 + after) << 5U, // cbz x1, ...
        0xF9401260U,                     // ldr x0, [x19, #0x20]
        arm64::page_of(17, {at, copy}),
        arm64::add_offset_of(17, copy),
        0xD63F0220U, // blr x17
    });
  };
  const auto leave = [&] {
    write(std::array{arm64::page_of(16, {at, back}), arm64::add_offset_of(16, back), arm64::jump(16)});
  };
  for (const Enum &known : enums_) {
    if (!known.picked) {
      continue;
    }
    const std::uint64_t picked =
        process.expose("script picked a value", [&picked = known.picked](switchport::cpu::Core &core) {
          picked({.place = read_guest<std::uint32_t>(core.sp() + kKeptPlace), .places = 0, .pins = core.x(19)});
        });
    // The comparison, the stand-ins, the value, the call and the way back.
    const std::size_t words = 4 * known.stand_ins.size() + 7 + 3 + 3;
    write(std::array{
        arm64::page_of(10, {at, known.type}),
        arm64::add_offset_of(10, known.type),
        0xEB0A013FU,                                               // cmp x9, x10
        0x54000001U | static_cast<std::uint32_t>(words + 1) << 5U, // b.ne next
    });
    for (const StandIn &places : known.stand_ins) {
      write(stand_in(places));
    }
    pick_value(3);
    write(std::array{arm64::page_of(17, {at, picked}), arm64::add_offset_of(17, picked), 0xD63F0220U}); // blr x17
    leave();
  }
  pick_value(0);
  leave();
  process.write_code(place, std::array{arm64::page_of(16, {place, page}), arm64::jump(16)});
}

void ScriptChoices::join_going_on(switchport::kernel::Process &process, std::uint64_t base) {
  const std::uint64_t place = base + symbols::main::script_enum_impulse_choice;
  const std::uint64_t next_place = place + 2 * sizeof(std::uint32_t);
  const std::uint64_t follow = base + symbols::main::script_enum_impulse_wires + 2 * sizeof(std::uint32_t);
  const std::uint64_t page = process.add_page();
  const std::uint64_t going_on = process.expose("script goes on", [this](switchport::cpu::Core &core) {
    const Next chosen = next(read_guest<std::uint64_t>(read_guest<std::uint64_t>(core.x(20) + kNodeType)),
                             {.place = static_cast<std::uint32_t>(core.x(0)),
                              .places = static_cast<std::uint32_t>(core.x(21)),
                              .pins = core.x(19)});
    core.set_x(9, chosen ? 1 : 0);
    if (chosen) {
      core.set_x(20, *chosen);
    }
  });
  process.write_code(page,
                     std::array{
                         arm64::page_of(17, {page, going_on}),
                         arm64::add_offset_of(17, going_on),
                         0xD63F0220U, // blr x17
                         0xB50000C9U, // cbnz x9, chosen
                         0x11000C08U, // add w8, w0, #3
                         0x6B15001FU, // cmp w0, w21
                         arm64::page_of(16, {page, next_place}),
                         arm64::add_offset_of(16, next_place),
                         arm64::jump(16),
                         arm64::page_of(16, {page, follow}), // chosen:
                         arm64::add_offset_of(16, follow),
                         arm64::jump(16),
                     });
  process.write_code(place, std::array{arm64::page_of(16, {place, page}), arm64::jump(16)});
}

ScriptChoices::Next ScriptChoices::next(std::uint64_t type, const Choice &choice) const {
  for (const Enum &known : enums_) {
    if (known.goes_on && (known.type == 0 || known.type == type)) {
      if (const Next chosen = known.goes_on(choice)) {
        return chosen;
      }
    }
  }
  return std::nullopt;
}

} // namespace sparks::sparks_of_hope
