#pragma once

#include "script_nodes.h"

#include "switchport/game/game.h"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <vector>

namespace sparks::sparks_of_hope {

/// Joins in where the game's compiled scripts choose by an enum: a node that picks a value and one that goes on by one
/// of its outputs. See docs/script-choices.md.
class ScriptChoices {
public:
  /// Of a node that goes on: the pin of an enum's first output.
  static constexpr std::uint32_t kFirstOutput = 3;

  /// Places in an enum that take the wired input of another place, where they have none of their own.
  struct StandIn {
    std::uint32_t first = 0;
    std::uint32_t last = 0;
    std::uint32_t as = 0;
  };
  /// A node ran: which place was chosen, of how many that it knows, and its pins.
  struct Choice {
    std::uint32_t place = 0;
    std::uint32_t places = 0;
    std::uint64_t pins = 0;
  };
  /// Where a script goes on, instead of where the game would: at an address of wires in its memory, 0 for nowhere.
  using Next = std::optional<std::uint64_t>;

  struct Enum {
    /// The method table of the enum's type in the program.
    std::uint64_t type = 0;
    /// The later one wins.
    std::vector<StandIn> stand_ins;
    /// After a node picked a value, which stands in its output pin.
    std::function<void(const Choice &)> picked;
    /// Before a node goes on. For all enums of the game when `type` is 0.
    std::function<Next(const Choice &)> goes_on;
  };

  /// Before the game starts, which outlives this.
  ScriptChoices(switchport::Game &game, std::vector<Enum> enums);
  ScriptChoices(const ScriptChoices &) = delete;
  ScriptChoices &operator=(const ScriptChoices &) = delete;

private:
  void join_picking(switchport::kernel::Process &process, std::uint64_t base);
  void join_going_on(switchport::kernel::Process &process, std::uint64_t base);
  [[nodiscard]] Next next(std::uint64_t type, const Choice &choice) const;

  std::vector<Enum> enums_;
};

} // namespace sparks::sparks_of_hope
