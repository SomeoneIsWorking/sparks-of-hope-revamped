#pragma once

#include "switchport/game/game.h"

namespace sparks::sparks_of_hope {

/// Closes a race at the start of the game's two collector threads that ends the program; before the game starts. See
/// docs/collector-threads.md. Throws `std::runtime_error` when the program is not the version whose addresses are
/// known.
void repair_collector_threads(switchport::Game &game);

} // namespace sparks::sparks_of_hope
