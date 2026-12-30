#pragma once

#include "game_files.h"

#include <filesystem>
#include <functional>
#include <optional>
#include <span>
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

/// What the screen asks for.
struct FilesQuestion {
  /// The choices of earlier runs. For a game in it an add-on is enough.
  std::span<const KeptGame> kept;
  /// Files chosen before that are not there now, which the screen names.
  std::span<const std::filesystem::path> missing;
  /// The game the run is for, if it has to be a certain one.
  const Title *wanted = nullptr;
  /// For a question beside a running game: false once that ends, which takes the question back. The screen then also
  /// asks whether to play the chosen game at once.
  std::function<bool()> game_runs;
};

struct ChosenFiles {
  GameFiles files;
  /// Play that game now.
  bool now = true;
};

/// Asks the player for one game's files in a window of its own until the three open together. Returns nothing when the
/// player closes it. Throws `std::runtime_error` when it cannot be shown.
[[nodiscard]] std::optional<ChosenFiles> ask_for_game_files(const FilesQuestion &question,
                                                            const std::optional<SetupTrial> &trial);

} // namespace sparks
