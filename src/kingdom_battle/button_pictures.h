#pragma once

#include "snowdrop/button_pictures.h"

#include <vector>

namespace sparks::kingdom_battle {

/// The game's pictures of one button each. See docs/button-pictures.md.
[[nodiscard]] std::vector<snowdrop::ButtonPicture> button_pictures();

} // namespace sparks::kingdom_battle
