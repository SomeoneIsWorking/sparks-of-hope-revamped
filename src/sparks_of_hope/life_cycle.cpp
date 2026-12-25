#include "life_cycle.h"

#include "build.h"

#include "switchport/cpu/arm64_code.h"

#include <lucent/log.h>
#include <main_symbols.hpp>

#include <array>
#include <atomic>
#include <cstddef>

namespace sparks::sparks_of_hope {

namespace arm64 = switchport::cpu::arm64;

namespace {

/// A stage of a machine: its methods and itself.
struct Stage {
  std::uint64_t methods;
  std::uint64_t object;
};

/// What the program's code notes: the current stage, and the one within the main menu.
struct Notes {
  Stage stage;
  Stage menu_stage;
};

/// What the main menu leaves behind for the stage after it, as far as it is known.
struct MenuChoice {
  std::array<std::uint8_t, 0x39> before;
  std::uint8_t leaves;
  std::array<std::uint8_t, 2> between;
  std::uint32_t file;
  std::uint8_t has_file;
};
static_assert(offsetof(MenuChoice, file) == 0x3C && offsetof(MenuChoice, has_file) == 0x40);

/// Where a machine ran its stage, and where to note which.
struct Noting {
  std::uint64_t place;
  std::uint64_t note;
};

/// Has the program note a machine's stage each time it ran one.
void note_stage(switchport::kernel::Process &process, Noting noting) {
  const auto [place, note] = noting;
  const std::uint64_t page = process.add_page();
  const std::uint64_t next = place + 12;
  process.write_code(page,
                     std::array{
                         0xF9400A60U, // ldr x0, [x19, #0x10]
                         0xF9400BF3U, // ldr x19, [sp, #0x10]
                         0xF9400008U, // ldr x8, [x0]
                         arm64::page_of(9, {page, note}),
                         arm64::add_offset_of(9, note),
                         0xA9000128U, // stp x8, x0, [x9]
                         arm64::page_of(16, {page, next}),
                         arm64::add_offset_of(16, next),
                         arm64::jump(16),
                     });
  process.write_code(place,
                     std::array{arm64::page_of(16, {place, page}), arm64::add_offset_of(16, page), arm64::jump(16)});
}

} // namespace

LifeCycle::LifeCycle(switchport::Game &game)
    : base_(known_program(game, kBuild).base), notes_(game.process().add_page()) {
  note_stage(game.process(),
             {.place = base_ + symbols::main::life_cycle_stage_ran, .note = notes_ + offsetof(Notes, stage)});
  note_stage(game.process(),
             {.place = base_ + symbols::main::main_menu_stage_ran, .note = notes_ + offsetof(Notes, menu_stage)});
}

bool LifeCycle::start_file(std::uint32_t file) {
  if (stage() != "main menu") {
    return false;
  }
  // NOLINTBEGIN(performance-no-int-to-ptr)
  const std::uint64_t menu = reinterpret_cast<const Notes *>(notes_)->menu_stage.object;
  auto &choice = **reinterpret_cast<MenuChoice **>(menu + sizeof(std::uint64_t));
  // NOLINTEND(performance-no-int-to-ptr)
  lucent::debug("life", "the menu's choice is at {:#x}", reinterpret_cast<std::uint64_t>(&choice));
  choice.file = file;
  choice.has_file = 1;
  std::atomic_ref(choice.leaves).store(1, std::memory_order_release);
  return true;
}

std::string_view LifeCycle::stage() const {
  auto &notes = *reinterpret_cast<Notes *>(notes_); // NOLINT(performance-no-int-to-ptr)
  const std::uint64_t stage = std::atomic_ref(notes.stage.methods).load(std::memory_order_relaxed);
  if (stage == base_ + symbols::main::stage_main_menu) {
    const std::uint64_t within = std::atomic_ref(notes.menu_stage.methods).load(std::memory_order_relaxed);
    return within == base_ + symbols::main::menu_stage_update ? "main menu" : "opening the main menu";
  }
  if (stage == base_ + symbols::main::stage_preparing) {
    return "loading";
  }
  if (stage == base_ + symbols::main::stage_playing) {
    return "playing";
  }
  return stage == base_ + symbols::main::stage_leaving ? "leaving" : "starting";
}

} // namespace sparks::sparks_of_hope
