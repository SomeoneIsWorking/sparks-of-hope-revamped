#pragma once

#include "switchport/game/game.h"

namespace sparks::sparks_of_hope {

/// Closes a race in the game's film player that ends the program at start-up; before the game starts. See
/// docs/film-player.md. Throws `std::runtime_error` when the program is not the version whose addresses are known.
void repair_film_player(switchport::Game &game);

} // namespace sparks::sparks_of_hope
