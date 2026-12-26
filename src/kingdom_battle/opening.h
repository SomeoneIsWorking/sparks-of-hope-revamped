#pragma once

#include "snowdrop/graph_nodes.h"

#include <atomic>
#include <cstdint>
#include <vector>

namespace sparks::kingdom_battle {

/// Ends the warning and the logos before the title when asked. See docs/opening.md.
class Opening {
public:
  /// What the graph of the opening needs, `base` being where the program is. This has to outlive them.
  [[nodiscard]] std::vector<snowdrop::NodeChange> changes(std::uint64_t base);

  /// Does nothing once they are over. Any thread.
  void skip() {
    skipped_ = true;
  }

private:
  std::atomic<bool> skipped_ = false;
};

} // namespace sparks::kingdom_battle
