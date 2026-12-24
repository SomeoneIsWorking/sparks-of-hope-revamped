#include "snowdrop/picture_size.h"

#include "player_options.h"

#include <lucent/log.h>

#include <algorithm>

namespace sparks::snowdrop {

namespace {

/// The engine's own limit, for pictures of `kConsoleLines`.
inline constexpr std::uint64_t kRenderTargetBytes = 300U << 20U;

} // namespace

PictureSize picture_size(long lines) {
  const auto larger = static_cast<std::uint64_t>(std::max(lines, kConsoleLines));
  const PictureSize size{.width = static_cast<std::uint16_t>(lines * 16 / 9),
                         .height = static_cast<std::uint16_t>(lines),
                         .render_target_bytes = static_cast<std::uint32_t>(kRenderTargetBytes * larger * larger /
                                                                           (kConsoleLines * kConsoleLines))};
  lucent::info("engine", "pictures of {}x{}", size.width, size.height);
  return size;
}

} // namespace sparks::snowdrop
