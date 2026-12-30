#pragma once

#include "switchport/game/game.h"

namespace sparks::sparks_of_hope {

/// Closes a race between the game's loading of its menus and the making of a type they need, which ends the program;
/// before the game starts. See docs/interface-loading.md. Throws `std::runtime_error` when the program is not the
/// version whose addresses are known.
void repair_interface_loading(switchport::Game &game);

} // namespace sparks::sparks_of_hope
