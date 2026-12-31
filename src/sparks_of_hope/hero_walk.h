#pragma once

#include "switchport/game/game.h"

#include <cstdint>
#include <mutex>
#include <unordered_map>

namespace sparks::sparks_of_hope {

/// Keeps the heroes from changing between walking and running at every step above 30 pictures a second. See
/// docs/hero-walk.md.
class HeroWalk {
public:
  /// Before the game starts. Throws `std::runtime_error` when the program is not the version whose addresses are known.
  explicit HeroWalk(switchport::Game &game);

private:
  void take_mean(switchport::cpu::Core &core);
  /// Returns the speed of the step before, for a new hero the same one.
  float remember(std::uint64_t hero, float speed);

  std::uint64_t limit_;
  /// The heroes' steps run on several threads of the game.
  std::mutex mutex_;
  /// The speed of the last step, by where the game keeps the hero's walk.
  std::unordered_map<std::uint64_t, float> last_;
};

} // namespace sparks::sparks_of_hope
