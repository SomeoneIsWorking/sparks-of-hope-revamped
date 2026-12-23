#pragma once

#include "switchport/game/game.h"

namespace sparks {

/// The console's lines of a picture on a television.
inline constexpr long kConsoleLines = 1080;
inline constexpr long kLeastLines = 720;
inline constexpr long kMostLines = 2160;

/// Makes the engine draw pictures of so many lines, 16 to 9; before the game starts.
void set_picture_size(switchport::Game &game, long lines);

} // namespace sparks
