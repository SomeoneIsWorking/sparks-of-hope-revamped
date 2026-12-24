#include "collector_threads.h"

#include "build.h"

#include "switchport/cpu/arm64_code.h"

#include <main_symbols.hpp>

#include <algorithm>
#include <array>
#include <cstring>

namespace sparks::sparks_of_hope {

namespace arm64 = switchport::cpu::arm64;

namespace {

inline constexpr std::size_t kStartLength = 7; // the start of the thread, which ends with its call
inline constexpr std::size_t kEventLength = 3; // the event's address, the call that makes it, the end flag
inline constexpr std::size_t kInstruction = sizeof(std::uint32_t);

void start_after_event(switchport::kernel::Process &process,
                       std::uint64_t place,
                       std::uint64_t start_thread,
                       std::uint64_t create_event) {
  std::array<std::uint32_t, kStartLength + kEventLength> code{};
  std::memcpy(code.data(), reinterpret_cast<const void *>(place), sizeof(code)); // NOLINT(performance-no-int-to-ptr)
  std::ranges::rotate(code, code.begin() + kStartLength);
  code[1] = arm64::call(place + kInstruction, create_event);
  code.back() = arm64::call(place + (code.size() - 1) * kInstruction, start_thread);
  process.write_code(place, code);
}

} // namespace

void repair_collector_threads(switchport::Game &game) {
  const std::uint64_t base = known_program(game, kBuild).base;
  const std::uint64_t create_event = base + symbols::main::event_create;
  start_after_event(game.process(),
                    base + symbols::main::load_object_gc_start,
                    base + symbols::main::load_object_gc_start_thread,
                    create_event);
  start_after_event(game.process(),
                    base + symbols::main::runtime_data_pack_gc_start,
                    base + symbols::main::runtime_data_pack_gc_start_thread,
                    create_event);
}

} // namespace sparks::sparks_of_hope
