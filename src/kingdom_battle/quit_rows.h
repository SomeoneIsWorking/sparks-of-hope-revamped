#pragma once

#include "quit_entry.h"
#include "snowdrop/graph_nodes.h"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace sparks::kingdom_battle {

/// Adds a row that ends the game below the game's own, in the pause menu and at the title. See docs/quit-entry.md.
class QuitRows {
public:
  explicit QuitRows(QuitEntry &entry) : entry_(entry) {}
  QuitRows(const QuitRows &) = delete;
  QuitRows &operator=(const QuitRows &) = delete;

  /// What the graphs of the menus need, `base` being where the program is. This has to outlive them.
  [[nodiscard]] std::vector<snowdrop::NodeChange> changes(std::uint64_t base);

private:
  using Changes = std::vector<snowdrop::NodeChange>;

  /// The game's own rows and which one is chosen, for a menu whose last row is the port's.
  struct Rows {
    std::int32_t own = 0;
    bool quit_chosen = false;
  };
  /// The nodes that matter in a graph that draws a page of the pause menu.
  struct Page {
    std::size_t nodes;
    std::size_t inputs;
    std::size_t row;
    std::size_t name;
  };

  void change_pause_menu(Changes &changes, std::uint64_t base);
  void change_add_on_pause_menu(Changes &changes, std::uint64_t base);
  void change_page(Changes &changes, const Page &page, std::uint64_t base);
  void change_title(Changes &changes, std::uint64_t base);
  /// The pause menu's first page is there, with so many rows.
  void show_first_page(const snowdrop::NodePins &count);
  static void add_a_row(snowdrop::NodePins &pins);
  static void find_options_row(snowdrop::NodePins &pins);
  /// The port's question in the pause menu, nothing for the game's own.
  [[nodiscard]] std::optional<std::string> question() const;
  /// The answer to the pause menu's question, which the game takes for its own row unless this keeps it.
  void take_answer(snowdrop::NodePins &pins);

  QuitEntry &entry_;
  Rows pause_;
  /// Set by the pause menu, for the page it draws next.
  bool first_page_ = false;
  Rows title_;
  /// The row of the page being drawn that is the port's, below 0 for a page without one, and the row being drawn.
  std::int32_t quit_row_ = -1;
  std::int32_t row_ = 0;
  std::int32_t title_row_ = 0;
};

} // namespace sparks::kingdom_battle
