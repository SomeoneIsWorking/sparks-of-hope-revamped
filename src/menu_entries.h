#pragma once

#include "player_options.h"
#include "settings_menu.h"

#include <vector>

namespace sparks {

/// The port's settings as the game's own menu shows them. `options` outlives them.
[[nodiscard]] std::vector<SettingsMenu::Entry> menu_entries(PlayerOptions &options);

} // namespace sparks
