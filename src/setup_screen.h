#pragma once

#include "game_files.h"

#include <filesystem>
#include <optional>
#include <vector>

namespace sparks {

struct Title;

/// For tests: the screen without a window. It is given `chosen` as if the player chose them, then leaves its picture.
struct SetupTrial {
  std::vector<std::filesystem::path> chosen;
  /// Raw ARGB pixels, for `external/setup-ui/tools/frame_png.py`.
  std::filesystem::path picture;
  int width = 960;
  int height = 540;
};

/// Asks the player for one game's files in a window of its own until the three open together. An add-on is enough for a
/// game in `kept`, the choices of earlier runs. `missing` are files chosen before that are not there now, which it names;
/// `wanted` is the game the run is for, if it has to be a certain one. Returns nothing when the player closes it. Throws
/// `std::runtime_error` when it cannot be shown.
[[nodiscard]] std::optional<GameFiles> ask_for_game_files(const std::vector<KeptGame> &kept,
                                                          const std::vector<std::filesystem::path> &missing,
                                                          const Title *wanted,
                                                          const std::optional<SetupTrial> &trial);

} // namespace sparks
