#pragma once

#include "switchport/game/game.h"

#include <cstdint>

namespace sparks {

/// Everything a run is told from outside, read once at start-up.
struct Config {
  switchport::GameOptions game;
  bool fullscreen = false;
  std::uint16_t control_port = 0;
  /// The most pictures a second; the console's game has 30.
  float frame_limit = 60;
};

/// A run by tools, which shows nothing on the screen.
[[nodiscard]] bool is_hidden_run();

/// Reads the `SPARKS_*` variables. Throws `std::runtime_error` naming what is missing.
[[nodiscard]] Config read_config();

} // namespace sparks
