#pragma once

#include "switchport/game/game.h"

#include <cstddef>
#include <functional>
#include <span>
#include <vector>

namespace sparks::sparks_of_hope {

/// Changes the game's data as it is unpacked, a page of at most 64 KiB at a time. See docs/data-pages.md.
class DataPages {
public:
  /// Changes a page's bytes in place, or leaves a page alone that is not the one it knows. Runs on any of the game's
  /// threads.
  using Edit = std::function<void(std::span<char> page)>;

  /// `edits` are tried on pages of exactly `size` bytes.
  struct Rule {
    std::size_t size = 0;
    Edit edit;
  };

  DataPages(switchport::Game &game, std::vector<Rule> rules);

private:
  void unpacked(std::uint64_t page, std::size_t size) const;

  std::vector<Rule> rules_;
};

} // namespace sparks::sparks_of_hope
