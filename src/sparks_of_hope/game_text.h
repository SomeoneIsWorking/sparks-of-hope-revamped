#pragma once

#include "switchport/game/game.h"

#include <cstdint>
#include <functional>
#include <map>
#include <mutex>
#include <string>

namespace sparks::sparks_of_hope {

/// The port's own words, found by the game under identifiers its language files do not have. See docs/game-text.md.
class GameText {
public:
  /// The first half of the identifier of every text of the port.
  static constexpr std::uint64_t kPort = 0x5350524B00000001;

  /// Makes a text when the game looks it up, on any of its threads.
  using Text = std::function<std::string()>;
  /// By the second half of the identifier.
  using Texts = std::map<std::uint64_t, Text>;

  GameText(switchport::Game &game, Texts texts);

private:
  Texts texts_;
  /// The last text each thread looked up, which it copies right after.
  std::map<const switchport::cpu::Core *, std::string> last_;
  std::mutex mutex_;
};

} // namespace sparks::sparks_of_hope
