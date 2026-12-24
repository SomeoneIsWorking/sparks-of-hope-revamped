#include "frame_limit.h"

#include "known_build.h"

#include <lucent/log.h>
#include <main_symbols.hpp>

#include <atomic>

namespace sparks::sparks_of_hope {

FrameLimit::FrameLimit(const switchport::Game &game) {
  // The engine's own "fpslimit" option, read at every frame ahead of what the game's modes ask for.
  limit_ = known_program(game).base + symbols::main::g_fps_option_most;
}

void FrameLimit::set(float pictures_per_second) {
  auto &option = *reinterpret_cast<float *>(limit_); // NOLINT(performance-no-int-to-ptr)
  std::atomic_ref(option).store(pictures_per_second, std::memory_order_relaxed);
  lucent::info("frames", "at most {} pictures a second", pictures_per_second);
}

} // namespace sparks::sparks_of_hope
