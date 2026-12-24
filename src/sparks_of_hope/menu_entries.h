#pragma once

#include "player_options.h"
#include "settings_menu.h"
#include "updates.h"

#include <vector>

namespace sparks::sparks_of_hope {

/// The port's settings as the game's own menu shows them. `options` and `updates` outlive them; without `updates` the
/// menu does not speak of new versions.
[[nodiscard]] std::vector<SettingsMenu::Entry> menu_entries(PlayerOptions &options, Updates *updates);

} // namespace sparks::sparks_of_hope
