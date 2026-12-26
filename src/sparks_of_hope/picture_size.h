#pragma once

#include "snowdrop/picture_size.h"

#include "switchport/game/game.h"

namespace sparks::sparks_of_hope {

/// Prepares the program for pictures of any size, with `lines` from the start, and returns where the sizes are;
/// before the game starts.
[[nodiscard]] snowdrop::PictureSize::Places prepare_picture_size(switchport::Game &game, long lines);

} // namespace sparks::sparks_of_hope
