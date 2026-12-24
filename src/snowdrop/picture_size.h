#pragma once

#include <cstdint>

namespace sparks::snowdrop {

/// The size of the engine's pictures, 16 to 9, and the memory they need. See docs/picture-size.md.
struct PictureSize {
  std::uint16_t width;
  std::uint16_t height;
  /// The most bytes the engine may take for its render targets.
  std::uint32_t render_target_bytes;
};

/// Logs the choice too.
[[nodiscard]] PictureSize picture_size(long lines);

} // namespace sparks::snowdrop
