#pragma once

#include "switchport/game/game.h"

namespace sparks {

/// The game's program. Throws `std::runtime_error` when it is not the version whose addresses are known.
[[nodiscard]] const switchport::kernel::Module &known_program(const switchport::Game &game);

} // namespace sparks
