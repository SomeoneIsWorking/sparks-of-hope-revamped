#pragma once

#include "switchport/game/game.h"

#include <cstdint>

namespace sparks::sparks_of_hope {

/// The most pictures a second the game makes; its own limit is 30.
class FrameLimit {
public:
  /// Throws `std::runtime_error` when the program is not the version whose addresses are known.
  explicit FrameLimit(const switchport::Game &game);

  /// Takes effect at the game's next frame. Up to 30 the game shows each picture for two refreshes, above for one.
  void set(float pictures_per_second);

private:
  std::uint64_t limit_;
};

} // namespace sparks::sparks_of_hope
