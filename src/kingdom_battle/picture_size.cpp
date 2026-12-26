#include "kingdom_battle/picture_size.h"

#include "kingdom_battle/build.h"
#include "player_options.h"

#include "switchport/cpu/arm64_code.h"

#include <kingdom_battle_symbols.hpp>

#include <array>

namespace sparks::kingdom_battle {

namespace arm64 = switchport::cpu::arm64;

namespace {

inline constexpr std::uint32_t kWholeScale = 0x1E2E1000; // fmov s0, #1.0

} // namespace

snowdrop::PictureSize::Places prepare_picture_size(switchport::Game &game, long lines) {
  namespace places = symbols::kingdom_battle;
  const std::uint64_t base = known_program(game, kBuild).base;
  switchport::kernel::Process &process = game.process();
  const snowdrop::Pictures largest = snowdrop::pictures_of(kMostLines);
  process.write_code(base + places::display_size_width, std::array{arm64::move(9, largest.width)});
  process.write_code(base + places::display_size_height, std::array{arm64::move(8, largest.height)});
  process.write_code(base + places::graphics_heap_most_render_targets,
                     std::array{snowdrop::most_render_target_bytes()});
  // The other way round than the program has them: the lower half first, which clears the upper one.
  const snowdrop::Pictures chosen = snowdrop::pictures_of(lines);
  process.write_code(base + places::small_size_height,
                     std::array{arm64::move(8, chosen.width), arm64::move_upper(8, chosen.height)});
  // The game draws its scenes at five sixths of the picture on a television.
  process.write_code(base + places::docked_scene_scale, std::array{kWholeScale});
  return {.set_second = base + places::swapchain_add_small_size,
          .takes_address = true,
          .use_second = base + places::swapchain_use_small_size,
          .current = base + places::swapchain_current,
          .made = base + places::small_size_made,
          .turn = base + places::application_run_frame,
          .open = base + places::draw_commands_open,
          .pending = base + places::draw_commands_pending,
          .send = base + places::draw_commands_send,
          .close = base + places::draw_commands_close,
          .queue = base + places::drawing_queue,
          .wait = base + places::drawing_wait,
          .release = base + places::object_release,
          .plain_function = base + places::g_plain_function,
          .take_picture = base + places::window_take_picture,
          .docked = base + places::docked_size};
}

} // namespace sparks::kingdom_battle
