#pragma once

#include "switchport/game/game.h"

#include <string_view>

namespace sparks {

/// The one version of a game's program whose addresses the port knows.
struct KnownBuild {
  /// Its build identifier, the zeros at the end left out.
  std::string_view id;
  /// The update that brings it, as the player reads it.
  std::string_view update;

  [[nodiscard]] bool matches(std::string_view build_id) const {
    return build_id.starts_with(id);
  }
};

/// The game's program. Throws `std::runtime_error` when it is another version.
[[nodiscard]] const switchport::kernel::Module &known_program(const switchport::Game &game, const KnownBuild &build);

} // namespace sparks
