#pragma once

#include "switchport/game/game.h"

#include <cstdint>
#include <map>
#include <string>

namespace sparks {

/// The port's own words, found by the game under identifiers its language files do not have. See docs/game-text.md.
class GameText {
public:
  /// The first half of the identifier of every text of the port.
  static constexpr std::uint64_t kPort = 0x5350524B00000001;

  /// By the second half of the identifier.
  using Texts = std::map<std::uint64_t, std::string>;

  GameText(switchport::Game &game, Texts texts);

private:
  Texts texts_;
};

} // namespace sparks
