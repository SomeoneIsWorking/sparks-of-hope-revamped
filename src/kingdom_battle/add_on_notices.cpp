#include "kingdom_battle/add_on_notices.h"

#include <kingdom_battle_symbols.hpp>

#include <cstddef>

namespace sparks::kingdom_battle {

namespace {

/// Of moria/ui/graphs/mainmenu/startpage.muigraph.
inline constexpr std::size_t kNodes = 1339;
inline constexpr std::size_t kStepAfterStart = 1041;

/// What the title does next when it has no card to show.
inline constexpr std::int32_t kNoCards = 6;

} // namespace

std::vector<snowdrop::NodeChange> skip_add_on_notices(std::uint64_t base) {
  return {{.nodes = kNodes,
           .node = kStepAfterStart,
           .methods = base + symbols::kingdom_battle::node_set_int_methods,
           .before =
               [](snowdrop::NodePins &pins) {
                 pins.show_number(1, kNoCards);
               },
           .after = {},
           .text = {}}};
}

} // namespace sparks::kingdom_battle
