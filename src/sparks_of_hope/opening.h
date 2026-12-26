#pragma once

#include "life_cycle.h"

#include "switchport/game/game.h"

#include <cstdint>
#include <mutex>

namespace sparks::sparks_of_hope {

/// Ends the warning, the logos and their films before the title when asked. See docs/opening.md.
class Opening {
public:
  /// Before the game starts. `life` outlives this.
  Opening(switchport::Game &game, const LifeCycle &life);

  /// Does nothing once the title is there. Any thread.
  void skip();

private:
  /// A wait of the script that shows the opening.
  struct Wait {
    std::uint64_t runner = 0;
    std::uint64_t node = 0;
  };

  void start_wait(switchport::cpu::Core &core);
  void end_wait();

  const LifeCycle &life_;
  /// In the program's memory: the runner whose wait has to end, or 0.
  std::uint64_t ending_;
  std::mutex mutex_;
  bool skipped_ = false;
  Wait wait_;
};

} // namespace sparks::sparks_of_hope
