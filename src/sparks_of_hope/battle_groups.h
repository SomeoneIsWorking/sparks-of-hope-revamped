#pragma once

#include "switchport/game/game.h"

namespace sparks::sparks_of_hope {

/// Keeps the game from using objects behind the end of a list in some battles; before the game starts. See
/// docs/battle-groups.md. Throws `std::runtime_error` when the program is not the version whose addresses are known.
void repair_battle_groups(switchport::Game &game);

} // namespace sparks::sparks_of_hope
