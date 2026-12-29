#include "picture_lines.h"

#include "player_options.h"

#include <algorithm>

namespace sparks {

namespace {

/// A window that is being dragged has a new size with each picture, and the engine makes all its pictures anew for
/// each.
constexpr std::chrono::milliseconds kSettled{150};

} // namespace

long lines_that_fit(switchport::host::PixelSize window) {
  if (window.width == 0 || window.height == 0) {
    return kConsoleLines;
  }
  const long lines = std::min<long>(window.height, (long{window.width} * 9 + 8) / 16);
  return std::clamp(lines / 2 * 2, kLeastLines, kMostLines); // halves of a picture have whole lines
}

PictureLines::PictureLines(long chosen, switchport::host::PixelSize window)
    : lines_(chosen == kWindowLines ? lines_that_fit(window) : chosen), chosen_(chosen),
      fitting_(lines_that_fit(window)) {}

void PictureLines::follow(long chosen, switchport::host::PixelSize window, Clock::time_point now) {
  if (window.width != 0 && lines_that_fit(window) != fitting_) {
    fitting_ = lines_that_fit(window);
    changed_ = now;
  }
  if (chosen != kWindowLines) {
    lines_ = chosen;
  } else if (chosen_ != kWindowLines || now - changed_ >= kSettled) {
    lines_ = fitting_;
  }
  chosen_ = chosen;
}

} // namespace sparks
