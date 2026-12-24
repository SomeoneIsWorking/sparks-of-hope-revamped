#include "engine_workers.h"

#include "build.h"
#include "title.h"

#include "switchport/cpu/arm64_code.h"

#include <lucent/log.h>
#include <main_symbols.hpp>

#include <array>

namespace sparks::sparks_of_hope {

namespace arm64 = switchport::cpu::arm64;

namespace {

inline constexpr std::uint32_t kAddWorkerToX10 = 0x8B334D4A; // add x10, x10, w19, uxtw #3

} // namespace

void set_engine_workers(switchport::Game &game, std::uint32_t count) {
  const std::uint64_t base = known_program(game, kBuild).base;
  switchport::kernel::Process &process = game.process();
  if (count != kConsoleWorkers) {
    // Each worker's graphics context has a place in a table that ends after the third: move it to a page of its own.
    const std::uint64_t page_place = base + symbols::main::graphics_worker_context_spare;
    process.write_code(page_place, std::array{arm64::page_of(10, {page_place, process.add_page()})});
    process.write_code(base + symbols::main::graphics_worker_context_index, std::array{kAddWorkerToX10});
    process.write_code(base + symbols::main::graphics_worker_context_offset, std::array{arm64::kNoOperation});
    process.write_code(base + symbols::main::jobs_short_count_argument,
                       std::array{arm64::move(0, static_cast<std::uint16_t>(count))});
  }
  lucent::info("engine", "{} threads for the work of a picture", count);
}

} // namespace sparks::sparks_of_hope
