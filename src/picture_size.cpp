#include "picture_size.h"

#include "known_build.h"

#include "switchport/cpu/arm64_code.h"

#include <lucent/log.h>
#include <main_symbols.hpp>

#include <array>

namespace sparks {

namespace arm64 = switchport::cpu::arm64;

void set_picture_size(switchport::Game &game, long lines) {
  const std::uint64_t base = known_program(game).base;
  const auto height = static_cast<std::uint16_t>(lines);
  const auto width = static_cast<std::uint16_t>(lines * 16 / 9);
  switchport::kernel::Process &process = game.process();
  process.write_code(base + symbols::main::display_size_width, std::array{arm64::move(8, width)});
  process.write_code(base + symbols::main::display_size_height, std::array{arm64::move_upper(8, height)});
  lucent::info("engine", "pictures of {}x{}", width, height);
}

} // namespace sparks
