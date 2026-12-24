#include "picture_size.h"

#include "known_build.h"
#include "player_options.h"

#include "switchport/cpu/arm64_code.h"

#include <lucent/log.h>
#include <main_symbols.hpp>

#include <algorithm>
#include <array>

namespace sparks::sparks_of_hope {

namespace arm64 = switchport::cpu::arm64;

namespace {

/// The engine's own limit, for pictures of `kConsoleLines`.
inline constexpr std::uint64_t kRenderTargetBytes = 300U << 20U;

/// The bytes grow with the number of pixels.
std::uint32_t render_target_bytes(long lines) {
  const auto larger = static_cast<std::uint64_t>(std::max(lines, kConsoleLines));
  return static_cast<std::uint32_t>(kRenderTargetBytes * larger * larger / (kConsoleLines * kConsoleLines));
}

} // namespace

void set_picture_size(switchport::Game &game, long lines) {
  const std::uint64_t base = known_program(game).base;
  const auto height = static_cast<std::uint16_t>(lines);
  const auto width = static_cast<std::uint16_t>(lines * 16 / 9);
  switchport::kernel::Process &process = game.process();
  process.write_code(base + symbols::main::display_size_width, std::array{arm64::move(8, width)});
  process.write_code(base + symbols::main::display_size_height, std::array{arm64::move_upper(8, height)});
  process.write_code(base + symbols::main::graphics_heap_most_render_targets, std::array{render_target_bytes(lines)});
  lucent::info("engine", "pictures of {}x{}", width, height);
}

} // namespace sparks::sparks_of_hope
