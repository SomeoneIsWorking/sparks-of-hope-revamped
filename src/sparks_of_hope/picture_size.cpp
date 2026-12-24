#include "sparks_of_hope/picture_size.h"

#include "snowdrop/picture_size.h"
#include "sparks_of_hope/build.h"

#include "switchport/cpu/arm64_code.h"

#include <main_symbols.hpp>

#include <array>

namespace sparks::sparks_of_hope {

namespace arm64 = switchport::cpu::arm64;

void set_picture_size(switchport::Game &game, long lines) {
  const std::uint64_t base = known_program(game, kBuild).base;
  const snowdrop::PictureSize size = snowdrop::picture_size(lines);
  switchport::kernel::Process &process = game.process();
  process.write_code(base + symbols::main::display_size_width, std::array{arm64::move(8, size.width)});
  process.write_code(base + symbols::main::display_size_height, std::array{arm64::move_upper(8, size.height)});
  process.write_code(base + symbols::main::graphics_heap_most_render_targets, std::array{size.render_target_bytes});
}

} // namespace sparks::sparks_of_hope
