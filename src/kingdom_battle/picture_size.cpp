#include "kingdom_battle/picture_size.h"

#include "kingdom_battle/build.h"
#include "snowdrop/picture_size.h"

#include "switchport/cpu/arm64_code.h"

#include <kingdom_battle_symbols.hpp>

#include <array>

namespace sparks::kingdom_battle {

namespace arm64 = switchport::cpu::arm64;

namespace {

inline constexpr std::uint32_t kWholeScale = 0x1E2E1000; // fmov s0, #1.0

} // namespace

void set_picture_size(switchport::Game &game, long lines) {
  namespace places = symbols::kingdom_battle;
  const std::uint64_t base = known_program(game, kBuild).base;
  const snowdrop::PictureSize size = snowdrop::picture_size(lines);
  switchport::kernel::Process &process = game.process();
  process.write_code(base + places::display_size_width, std::array{arm64::move(9, size.width)});
  process.write_code(base + places::display_size_height, std::array{arm64::move(8, size.height)});
  process.write_code(base + places::graphics_heap_most_render_targets, std::array{size.render_target_bytes});
  // The game draws its scenes at five sixths of the picture on a television.
  process.write_code(base + places::docked_scene_scale, std::array{kWholeScale});
}

} // namespace sparks::kingdom_battle
