#pragma once

#include "switchport/host/pixel_size.h"

#include <chrono>

namespace sparks {

/// The lines of the largest 16 to 9 picture that fits a window, within what the engines can draw.
[[nodiscard]] long lines_that_fit(switchport::host::PixelSize window);

/// How many lines the game's pictures get: those the player chose, or else those of the window. See
/// docs/picture-size.md.
class PictureLines {
public:
  using Clock = std::chrono::steady_clock;

  /// `window` has no size where there is no window.
  PictureLines(long chosen, switchport::host::PixelSize window);

  /// Takes a choice at once, and a new size of the window when it has stopped changing.
  void follow(long chosen, switchport::host::PixelSize window, Clock::time_point now);
  [[nodiscard]] long get() const {
    return lines_;
  }

private:
  long lines_;
  long chosen_;
  long fitting_;
  Clock::time_point changed_;
};

} // namespace sparks
