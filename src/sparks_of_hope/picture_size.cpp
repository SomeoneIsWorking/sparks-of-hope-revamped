#include "sparks_of_hope/picture_size.h"

#include "player_options.h"
#include "sparks_of_hope/build.h"

#include "switchport/cpu/arm64_code.h"

#include <main_symbols.hpp>

#include <array>

namespace sparks::sparks_of_hope {

namespace arm64 = switchport::cpu::arm64;

snowdrop::PictureSize::Places prepare_picture_size(switchport::Game &game, long lines) {
  namespace places = symbols::main;
  const std::uint64_t base = known_program(game, kBuild).base;
  switchport::kernel::Process &process = game.process();
  const snowdrop::Pictures largest = snowdrop::pictures_of(kMostLines);
  process.write_code(base + places::display_size_width, std::array{arm64::move(8, largest.width)});
  process.write_code(base + places::display_size_height, std::array{arm64::move_upper(8, largest.height)});
  process.write_code(base + places::graphics_heap_most_render_targets,
                     std::array{snowdrop::most_render_target_bytes()});
  const snowdrop::Pictures chosen = snowdrop::pictures_of(lines);
  process.write_code(base + places::display_second_width, std::array{arm64::move(21, chosen.width)});
  process.write_code(base + places::display_second_height, std::array{arm64::move_upper(21, chosen.height)});
  return {.set_second = base + places::display_set_second,
          .takes_address = false,
          .use_second = base + places::display_use_second,
          .current = base + places::display_current,
          .made = base + places::display_second_made,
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
          .docked = base + places::performance_mode_size,
          .set_scene = base + places::scene_scale_set,
          .scene_part = base + places::g_scene_scale_place,
          .scene_is_smaller = base + places::g_scene_scaled_place,
          .scene_changed = base + places::g_scene_scale_changed_place};
}

} // namespace sparks::sparks_of_hope
