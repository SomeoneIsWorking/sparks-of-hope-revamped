#include "engine_workers.h"

#include "known_build.h"

#include <lucent/log.h>
#include <main_symbols.hpp>

#include <array>

namespace sparks {

namespace {

inline constexpr std::uint64_t kPage = 0x1000;

/// mov w0, #value
constexpr std::uint32_t move_to_w0(std::uint32_t value) {
  return 0x52800000U | value << 5U;
}

/// adrp x10, <page>
constexpr std::uint32_t page_to_x10(std::uint64_t from, std::uint64_t page) {
  const auto pages = static_cast<std::uint32_t>(page / kPage - from / kPage);
  return 0x9000000AU | (pages & 3U) << 29U | (pages >> 2U & 0x7FFFFU) << 5U;
}

inline constexpr std::uint32_t kAddWorkerToX10 = 0x8B334D4A; // add x10, x10, w19, uxtw #3
inline constexpr std::uint32_t kNoOperation = 0xD503201F;

} // namespace

void set_engine_workers(switchport::Game &game, std::uint32_t count) {
  const std::uint64_t base = known_program(game).base;
  switchport::kernel::Process &process = game.process();
  if (count != kConsoleWorkers) {
    // Each worker's graphics context has a place in a table that ends after the third: move it to a page of its own.
    const std::uint64_t page_place = base + symbols::main::graphics_worker_context_spare;
    process.write_code(page_place, std::array{page_to_x10(page_place, process.add_data_page())});
    process.write_code(base + symbols::main::graphics_worker_context_index, std::array{kAddWorkerToX10});
    process.write_code(base + symbols::main::graphics_worker_context_offset, std::array{kNoOperation});
    process.write_code(base + symbols::main::jobs_short_count_argument, std::array{move_to_w0(count)});
  }
  lucent::info("engine", "{} threads for the work of a picture", count);
}

} // namespace sparks
