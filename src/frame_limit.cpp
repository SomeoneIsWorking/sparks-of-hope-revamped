#include "frame_limit.h"

#include <lucent/log.h>
#include <main_symbols.hpp>

#include <atomic>
#include <stdexcept>

namespace sparks {

namespace {

inline constexpr std::string_view kKnownBuild = "5b76a43b231e0640521ac66203f7c178";

} // namespace

FrameLimit::FrameLimit(const switchport::Game &game) {
  const switchport::kernel::Module &main = game.module("main");
  if (!main.build_id.starts_with(kKnownBuild)) {
    throw std::runtime_error("this is not update 1.6.2225577 of the game");
  }
  // The engine's own "fpslimit" option, read at every frame ahead of what the game's modes ask for.
  limit_ = main.base + symbols::main::g_fps_option_most;
}

void FrameLimit::set(float pictures_per_second) {
  auto &option = *reinterpret_cast<float *>(limit_); // NOLINT(performance-no-int-to-ptr)
  std::atomic_ref(option).store(pictures_per_second, std::memory_order_relaxed);
  lucent::info("frames", "at most {} pictures a second", pictures_per_second);
}

} // namespace sparks
