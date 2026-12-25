#pragma once

#include "switchport/game/game.h"

#include <cstdint>
#include <string_view>

namespace sparks::sparks_of_hope {

/// Knows which stage of its life the game is in, from starting up to playing. See the decomp's
/// docs/notes/life-cycle.md.
class LifeCycle {
public:
  /// Before the game starts.
  explicit LifeCycle(switchport::Game &game);

  /// "starting", "opening the main menu", "main menu", "loading", "playing" or "leaving".
  [[nodiscard]] std::string_view stage() const;
  /// Leaves the main menu for a saved file, counted from 0, as if it had been chosen. False when the game is not there.
  bool start_file(std::uint32_t file);

private:
  std::uint64_t base_;
  /// In the program's memory; its code writes the stages there.
  std::uint64_t notes_;
};

} // namespace sparks::sparks_of_hope
