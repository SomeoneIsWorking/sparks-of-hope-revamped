#pragma once

#include "chooser/game_chooser.h"
#include "config.h"
#include "game_library.h"
#include "player_options.h"

#include <cstddef>
#include <optional>
#include <span>

namespace sparks {

/// Which of the player's games this run plays: the one the command line or the environment names, the only one, the one
/// an update interrupted, or the one they pick.
class GameChoice {
public:
  /// The three outlive this.
  GameChoice(const Config &config, PlayerOptions &options, std::span<const OwnedGame> games)
      : config_(config), options_(options), games_(games) {}

  /// Null when the player closed the window. Throws `std::runtime_error` when a named game is not among them.
  [[nodiscard]] const OwnedGame *make();
  /// Takes the choice's window away, once the game has its own.
  void close_window() {
    chooser_.reset();
  }

private:
  [[nodiscard]] const OwnedGame &named() const;
  /// The place in `games_` of the game played last; the first when it is gone.
  [[nodiscard]] std::size_t played_last() const;
  [[nodiscard]] const OwnedGame *pick();

  const Config &config_;
  PlayerOptions &options_;
  std::span<const OwnedGame> games_;
  std::optional<chooser::GameChooser> chooser_;
};

} // namespace sparks
