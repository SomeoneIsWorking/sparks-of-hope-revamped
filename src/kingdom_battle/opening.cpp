#include "kingdom_battle/opening.h"

#include <kingdom_battle_symbols.hpp>

#include <cstddef>

namespace sparks::kingdom_battle {

using snowdrop::NodeChange;
using snowdrop::NodePins;

namespace {

namespace places = symbols::kingdom_battle;

/// Of moria/ui/graphs/boot/boot.muigraph.
inline constexpr std::size_t kNodes = 242;
inline constexpr std::size_t kPageShown = 107;
inline constexpr std::size_t kWarningOver = 123;
inline constexpr std::size_t kLogoOver = 142;

inline constexpr std::int32_t kFilmPage = 2;
inline constexpr std::int32_t kLogoPage = 3;

} // namespace

std::vector<NodeChange> Opening::changes(std::uint64_t base) {
  const auto end = [this](NodePins &pins) {
    if (skipped_) {
      pins.set_flag(0, true);
    }
  };
  // Only the film's end leaves its page, so the page after it is run in its place, which goes on by itself.
  const auto pass_film = [this](NodePins &pins) {
    if (skipped_ && pins.number(1) == kFilmPage) {
      pins.show_number(1, kLogoPage);
    }
  };
  return {{.nodes = kNodes,
           .node = kPageShown,
           .methods = base + places::node_multi_select_execute_methods,
           .before = pass_film,
           .after = {},
           .text = {}},
          {.nodes = kNodes,
           .node = kWarningOver,
           .methods = base + places::node_animation_stopped_methods,
           .before = {},
           .after = end,
           .text = {}},
          {.nodes = kNodes,
           .node = kLogoOver,
           .methods = base + places::node_animation_stopped_methods,
           .before = {},
           .after = end,
           .text = {}}};
}

} // namespace sparks::kingdom_battle
