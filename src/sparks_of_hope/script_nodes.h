#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace sparks::sparks_of_hope {

/// The nodes of one of the game's compiled scripts and how they are wired. See docs/settings-menu.md.
class ScriptNodes {
public:
  struct Wire {
    std::int16_t node = 0;
    std::int16_t input = 0;
  };

  /// `pins` are those of a node that runs, `output` one of them that is wired.
  ScriptNodes(std::uint64_t pins, std::size_t output);

  /// The places an output of the running node leads to; empty when it is not wired.
  [[nodiscard]] static std::vector<Wire> wires_of(std::uint64_t pins, std::size_t pin);
  /// How many pins a node has, and where each leads; empty for inputs and pins that carry a value.
  [[nodiscard]] std::vector<std::vector<Wire>> outputs(std::int16_t node) const;
  /// The first wire from `start`, by the fewest steps, to a node with `pins` pins.
  [[nodiscard]] std::optional<Wire> find(const std::vector<Wire> &start, std::size_t pins) const;

private:
  std::uint64_t script_ = 0;
  std::uint64_t constants_ = 0;
  std::uint16_t constant_count_ = 0;
  std::uint16_t wires_kind_ = 0;
};

} // namespace sparks::sparks_of_hope
