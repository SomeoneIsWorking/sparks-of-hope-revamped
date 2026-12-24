#pragma once

#include "snowdrop/button_pictures.h"

#include <vector>

namespace sparks::sparks_of_hope {

/// The game's sheets with buttons on them. See docs/button-pictures.md.
[[nodiscard]] std::vector<snowdrop::ButtonPicture> button_pictures();

} // namespace sparks::sparks_of_hope
