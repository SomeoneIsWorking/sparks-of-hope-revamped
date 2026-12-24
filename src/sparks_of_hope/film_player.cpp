#include "film_player.h"

#include "build.h"

#include "switchport/cpu/arm64_code.h"

#include <main_symbols.hpp>

#include <array>

namespace sparks::sparks_of_hope {

namespace arm64 = switchport::cpu::arm64;

void repair_film_player(switchport::Game &game) {
  const std::uint64_t base = known_program(game, kBuild).base;
  switchport::kernel::Process &process = game.process();
  const std::uint64_t load = base + symbols::main::bink_mutex_try_lock_load;
  const std::uint64_t next = base + symbols::main::bink_mutex_try_lock_thread;
  const std::uint64_t busy = base + symbols::main::bink_mutex_try_lock_busy;
  const std::uint64_t page = process.add_page();
  // The two instructions this replaces, and between them: a mutex that is not made yet is a busy one.
  process.write_code(page,
                     std::array{
                         0xF9403C13U, // ldr x19, [x0, #0x78]
                         0xB40000F3U, // cbz x19, busy
                         0xB9403668U, // ldr w8, [x19, #0x34]
                         0x340000A8U, // cbz w8, busy
                         0x2A0103F4U, // mov w20, w1
                         arm64::page_of(16, {page, next}),
                         arm64::add_offset_of(16, next),
                         arm64::jump(16),
                         arm64::page_of(16, {page, busy}), // busy:
                         arm64::add_offset_of(16, busy),
                         arm64::jump(16),
                     });
  process.write_code(load, std::array{arm64::page_of(16, {load, page}), arm64::jump(16)});
}

} // namespace sparks::sparks_of_hope
