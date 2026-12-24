#pragma once

#include "port_settings.h"
#include "snowdrop/graph_nodes.h"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace sparks::kingdom_battle {

/// Adds the port's settings to the Options page of the game's pause menu, below the game's own. See
/// docs/options-page.md.
class OptionsPage {
public:
  explicit OptionsPage(std::vector<Setting> settings) : settings_(std::move(settings)) {}
  OptionsPage(const OptionsPage &) = delete;
  OptionsPage &operator=(const OptionsPage &) = delete;

  /// What the graphs of the menu need, `base` being where the program is. This has to outlive them.
  [[nodiscard]] std::vector<snowdrop::NodeChange> changes(std::uint64_t base);

private:
  /// The nodes that matter in a graph that decides what the menu does. The story and the add-on have one each.
  struct Menu {
    std::size_t nodes;
    std::size_t row_count;
    std::uint64_t row_count_methods;
    std::size_t is_choice;
    std::size_t subtitle;
    std::size_t press;
    std::size_t press_side;
    std::size_t turn_over;
  };
  /// The nodes that matter in a graph that draws a page of the menu.
  struct Page {
    std::size_t nodes;
    std::size_t inputs;
    std::size_t row_count;
    /// The numbers of the row being drawn that its look and words come from; the one for its height is apart.
    std::vector<std::size_t> rows;
    std::size_t row_of_words;
    std::vector<std::size_t> is_credits;
    std::size_t is_choice;
    std::size_t name;
    std::size_t value;
  };

  void change_menu(std::vector<snowdrop::NodeChange> &changes, const Menu &menu, std::uint64_t base);
  void change_page(std::vector<snowdrop::NodeChange> &changes, const Page &page, std::uint64_t base);

  /// The setting of the port in a row of the page, null for the game's own rows.
  [[nodiscard]] const Setting *setting_in(std::int32_t row) const;
  [[nodiscard]] std::optional<std::string> description() const;
  [[nodiscard]] std::optional<std::string> name() const;
  [[nodiscard]] std::optional<std::string> value() const;
  void open_page(const snowdrop::NodePins &inputs);
  void press();

  std::vector<Setting> settings_;
  /// The game's own rows, which come first.
  std::int32_t own_rows_ = 2;
  std::int32_t selected_ = 0;
  bool right_ = false;
  /// Whether the page being drawn is Options, its first row in view and the row being drawn.
  bool is_options_ = false;
  std::int32_t first_ = 0;
  std::int32_t row_ = 0;
};

} // namespace sparks::kingdom_battle
