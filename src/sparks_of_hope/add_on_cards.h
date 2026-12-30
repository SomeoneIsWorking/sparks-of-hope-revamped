#pragma once

#include "switchport/game/game.h"

namespace sparks::sparks_of_hope {

/// Has the title go to its menu without the cards about unlocked add-ons; before the game starts. Throws
/// `std::runtime_error` when the program is not the version whose addresses are known.
void skip_add_on_cards(switchport::Game &game);

} // namespace sparks::sparks_of_hope
