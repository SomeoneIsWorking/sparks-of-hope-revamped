#pragma once

#include "config.h"
#include "player_options.h"
#include "title.h"

#include <filesystem>
#include <vector>

namespace sparks {

/// A game the player has, and what opens it.
struct OwnedGame {
  const Title *title = nullptr;
  std::filesystem::path key_file;
  std::vector<std::filesystem::path> packages;
};

/// The games this run may play, one of each title, in the order of `titles()`: the one the command line names, else
/// those in the folders the environment names, else those kept from before, with one the player chooses now if the
/// options ask for it or there is none. Empty when the player chose nothing. Throws `std::runtime_error` when a run by
/// tools has none.
[[nodiscard]] std::vector<OwnedGame> find_games(const Config &config, PlayerOptions &options);

} // namespace sparks
