#include "interface_loading.h"

#include "build.h"

#include "switchport/cpu/arm64_code.h"

#include <main_symbols.hpp>

#include <algorithm>
#include <array>
#include <cstring>
#include <span>
#include <utility>

namespace sparks::sparks_of_hope {

namespace arm64 = switchport::cpu::arm64;

namespace {

/// From the first instruction of loading to the call that makes the type.
inline constexpr std::size_t kLength =
    (symbols::main::ui_system_register - symbols::main::ui_system_load) / sizeof(std::uint32_t) + 1;

constexpr bool is_call(std::uint32_t instruction) {
  return instruction >> 26U == 0x25;
}

/// The same call from one instruction later.
constexpr std::uint32_t one_later(std::uint32_t call) {
  constexpr std::uint32_t kDistance = 0x3FFFFFF;
  return (call & ~kDistance) | ((call - 1) & kDistance);
}

} // namespace

void repair_interface_loading(switchport::Game &game) {
  const std::uint64_t base = known_program(game, kBuild).base;
  const std::uint64_t place = base + symbols::main::ui_system_load;
  std::array<std::uint32_t, kLength> code{};
  std::memcpy(code.data(), reinterpret_cast<const void *>(place), sizeof(code)); // NOLINT(performance-no-int-to-ptr)
  // The second instruction keeps an argument that the call would lose. The jumps in between stay in what moves.
  std::swap(code[0], code[1]);
  const std::span moved = std::span(code).subspan(1);
  std::ranges::rotate(moved, moved.end() - 1);
  for (std::uint32_t &instruction : moved.subspan(1)) {
    if (is_call(instruction)) {
      instruction = one_later(instruction);
    }
  }
  moved.front() = arm64::call(place + sizeof(std::uint32_t), base + symbols::main::ui_root_register);
  game.process().write_code(place, code);
}

} // namespace sparks::sparks_of_hope
