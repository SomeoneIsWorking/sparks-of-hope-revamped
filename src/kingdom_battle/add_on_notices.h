#pragma once

#include "snowdrop/graph_nodes.h"

#include <cstdint>
#include <vector>

namespace sparks::kingdom_battle {

/// Has the title go to its menu without the cards about unlocked add-ons, `base` being where the program is.
[[nodiscard]] std::vector<snowdrop::NodeChange> skip_add_on_notices(std::uint64_t base);

} // namespace sparks::kingdom_battle
