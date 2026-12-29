#pragma once

#include "switchport/game/game.h"

namespace sparks::sparks_of_hope {

/// Puts right what the game's interface works out for 1920x1080 alone: areas that end there and sizes that follow their
/// content; before the game starts. See docs/interface-areas.md. Throws `std::runtime_error` when the program is not
/// the version whose addresses are known.
void widen_interface_areas(switchport::Game &game);

} // namespace sparks::sparks_of_hope
