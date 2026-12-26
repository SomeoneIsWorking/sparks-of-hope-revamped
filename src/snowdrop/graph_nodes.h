#pragma once

#include "switchport/cpu/core.h"
#include "switchport/game/game.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace sparks::snowdrop {

/// The pins of a node while it runs, its outputs before its inputs.
class NodePins {
public:
  /// A value as the engine keeps it.
  using Value = std::array<std::uint64_t, 4>;

  /// `stand_in` has to stay until the node has run.
  NodePins(std::uint64_t pins, Value &stand_in) : pins_(pins), stand_in_(stand_in) {}

  [[nodiscard]] std::int32_t number(std::size_t pin) const;
  [[nodiscard]] bool flag(std::size_t pin) const;
  /// Changes an output that the node has set.
  void set_number(std::size_t pin, std::int32_t number);
  void set_flag(std::size_t pin, bool flag);
  /// The node finds this number at an input; for one input of a node.
  void show_number(std::size_t pin, std::int32_t number);
  /// The same for a text of up to `kLongestShown` letters, also where the graph has one from the game's translations.
  void show_text(std::size_t pin, std::string_view text);
  /// Moves the place on the screen that is the node's output up by so many lines of 1080.
  void move_up(float lines);

  static constexpr std::size_t kLongestShown = 15;

private:
  [[nodiscard]] std::uint64_t value_at(std::size_t pin) const;
  [[nodiscard]] std::uint64_t data_at(std::size_t pin) const;
  /// Puts a value of its own at an input and returns where it is.
  [[nodiscard]] std::uint64_t put_stand_in(std::size_t pin);

  std::uint64_t pins_;
  Value &stand_in_;
};

/// What the port adds to one node of one of the game's graphs. Everything here runs on the thread that runs the graph.
struct NodeChange {
  /// How many nodes its graph has, which tells the graph, and which of them it is; both as in the graph's file.
  std::size_t nodes;
  std::size_t node;
  /// The method table of its type.
  std::uint64_t methods;
  std::function<void(NodePins &)> before;
  std::function<void(NodePins &)> after;
  /// For a node with a text as its output: the text instead, or nothing to leave the node's own.
  std::function<std::optional<std::string>()> text;
};

/// Changes single nodes of the graphs that draw the game's menus, as the game loads them. See docs/graph-nodes.md.
class GraphNodes {
public:
  struct Program {
    /// `graph_nodes_made`, `graph_node_shared`, `graph_node_kept` and `string_assign` of the symbol map.
    std::uint64_t nodes_made;
    std::uint64_t node_shared;
    std::uint64_t node_kept;
    std::uint64_t string_assign;
  };

  /// Before the game starts, which outlives this. Changes of the same node follow one another in their order.
  GraphNodes(switchport::Game &game, const Program &program, std::vector<NodeChange> changes);
  GraphNodes(const GraphNodes &) = delete;
  GraphNodes &operator=(const GraphNodes &) = delete;

private:
  /// Takes the place of the method table of a changed node. The game's code reads it.
  struct Changed {
    /// What stands before a table's first method.
    std::array<std::uint64_t, 2> heading{};
    /// The longest table of the changed types has 88.
    std::array<std::uint64_t, 96> methods{};
    NodeChange change;
    std::uint64_t run = 0;
    NodePins::Value stand_in{};
    std::string text;
  };

  static Changed &changed(std::uint64_t node);
  void nodes_made(std::uint64_t graph);
  void take(Changed &change, std::uint64_t node) const;
  static void before(switchport::cpu::Core &core);
  static void after(switchport::cpu::Core &core);

  std::vector<Changed> changes_;
  /// The code that runs a changed node.
  std::uint64_t run_ = 0;
};

} // namespace sparks::snowdrop
