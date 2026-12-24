#pragma once

#include "switchport/game/game.h"

#include <string_view>

namespace sparks::sparks_of_hope {

/// Whether a program has the addresses the port knows, by its build identifier.
[[nodiscard]] bool is_known_build(std::string_view build_id);

/// The game's program. Throws `std::runtime_error` when it is not the version whose addresses are known.
[[nodiscard]] const switchport::kernel::Module &known_program(const switchport::Game &game);

} // namespace sparks::sparks_of_hope
