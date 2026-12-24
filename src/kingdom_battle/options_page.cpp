#include "kingdom_battle/options_page.h"

#include <kingdom_battle_symbols.hpp>

#include <algorithm>
#include <utility>

namespace sparks::kingdom_battle {

using snowdrop::NodeChange;
using snowdrop::NodePins;

namespace {

namespace places = symbols::kingdom_battle;

/// As many as have room above the buttons at the bottom.
inline constexpr std::int32_t kRowsInView = 4;

/// The outputs of the inputs of a page.
inline constexpr std::size_t kSelection = 3;
inline constexpr std::size_t kIsOptions = 18;

/// The game writes its rows in capitals.
std::string in_capitals(std::string text) {
  std::ranges::transform(text, text.begin(), [](char letter) {
    return letter >= 'a' && letter <= 'z' ? static_cast<char>(letter - 'a' + 'A') : letter;
  });
  return text;
}

} // namespace

std::vector<NodeChange> OptionsPage::changes(std::uint64_t base) {
  std::vector<NodeChange> changes;
  // moria/ui/graphs/pause_menu_manager.muigraph
  change_menu(changes,
              {.nodes = 877,
               .row_count = 308,
               .row_count_methods = places::node_add_int_methods,
               .is_choice = 222,
               .subtitle = 429,
               .press = 676,
               .press_side = 677,
               .turn_over = 680},
              base);
  // moria/ui/graphs/dlc/dlc03/dlc03_pause_menu_manager.muigraph
  change_menu(changes,
              {.nodes = 957,
               .row_count = 305,
               .row_count_methods = places::node_select_int_methods,
               .is_choice = 257,
               .subtitle = 495,
               .press = 755,
               .press_side = 756,
               .turn_over = 759},
              base);
  // moria/ui/graphs/pause_menu_generic.muigraph
  change_page(changes,
              {.nodes = 2690,
               .inputs = 1748,
               .row_count = 1753,
               .rows = {1960, 1963, 1964, 1965},
               .row_of_words = 1961,
               .is_credits = {1977, 1982},
               .is_choice = 1979,
               .name = 1983,
               .value = 2006},
              base);
  // moria/ui/graphs/pause_menu_generic_new.muigraph
  change_page(changes,
              {.nodes = 2817,
               .inputs = 1806,
               .row_count = 1811,
               .rows = {2066, 2069, 2070, 2071},
               .row_of_words = 2067,
               .is_credits = {2083, 2088},
               .is_choice = 2085,
               .name = 2089,
               .value = 2107},
              base);
  return changes;
}

void OptionsPage::change_menu(std::vector<NodeChange> &changes, const Menu &menu, std::uint64_t base) {
  const auto add = [&](std::size_t node, std::uint64_t methods) -> NodeChange & {
    return changes.emplace_back(NodeChange{
        .nodes = menu.nodes, .node = node, .methods = base + methods, .before = {}, .after = {}, .text = {}});
  };
  add(menu.row_count, menu.row_count_methods).after = [this](NodePins &pins) {
    own_rows_ = pins.number(0);
    pins.set_number(0, own_rows_ + static_cast<std::int32_t>(settings_.size()));
  };
  // Whether a confirmed row is one with a choice, which leaves the page, or the credits.
  add(menu.is_choice, places::node_less_int_methods).after = [this](NodePins &pins) {
    selected_ = pins.number(1);
    pins.set_flag(0, pins.flag(0) || setting_in(selected_) != nullptr);
  };
  add(menu.subtitle, places::node_loc_string_to_string_methods).text = [this] {
    return description();
  };
  // A press in a row of the port goes the way of one in the first row, which plays the sound of a change.
  add(menu.press, places::node_multi_select_execute_methods).before = [this](NodePins &pins) {
    if (setting_in(selected_) != nullptr) {
      pins.show_zero(1);
    }
  };
  add(menu.press_side, places::node_or_methods).after = [this](NodePins &pins) {
    right_ = pins.flag(1);
  };
  add(menu.turn_over, places::node_not_methods).after = [this](NodePins &pins) {
    if (setting_in(selected_) != nullptr) {
      pins.set_flag(0, pins.flag(1));
      press();
    }
  };
}

void OptionsPage::change_page(std::vector<NodeChange> &changes, const Page &page, std::uint64_t base) {
  const auto add = [&](std::size_t node, std::uint64_t methods) -> NodeChange & {
    return changes.emplace_back(NodeChange{
        .nodes = page.nodes, .node = node, .methods = base + methods, .before = {}, .after = {}, .text = {}});
  };
  add(page.inputs, places::node_inputs_methods).after = [this](NodePins &pins) {
    open_page(pins);
  };
  add(page.row_count, places::node_select_int_methods).after = [this](NodePins &pins) {
    if (is_options_) {
      pins.set_number(0, std::min(pins.number(0), kRowsInView));
    }
  };
  const auto scroll = [this](NodePins &pins) {
    pins.set_number(0, pins.number(0) + first_);
  };
  for (const std::size_t row : page.rows) {
    add(row, places::node_loop_index_methods).after = scroll;
  }
  add(page.row_of_words, places::node_loop_index_methods).after = [this, scroll](NodePins &pins) {
    scroll(pins);
    row_ = pins.number(0);
  };
  for (const std::size_t node : page.is_credits) {
    add(node, places::node_equal_int_methods).after = [this](NodePins &pins) {
      pins.set_flag(0, pins.flag(0) && setting_in(pins.number(1)) == nullptr);
    };
  }
  add(page.is_choice, places::node_less_int_methods).after = [this](NodePins &pins) {
    pins.set_flag(0, pins.flag(0) || setting_in(pins.number(1)) != nullptr);
  };
  add(page.name, places::node_loc_string_to_string_methods).text = [this] {
    return name();
  };
  add(page.value, places::node_loc_string_to_string_methods).text = [this] {
    return value();
  };
}

const Setting *OptionsPage::setting_in(std::int32_t row) const {
  const std::int64_t place = std::int64_t{row} - own_rows_;
  return place < 0 || place >= std::ssize(settings_) ? nullptr : &settings_[static_cast<std::size_t>(place)];
}

std::optional<std::string> OptionsPage::description() const {
  const Setting *setting = setting_in(selected_);
  return setting == nullptr ? std::nullopt : std::optional(setting->choices.at(setting->chosen()).description());
}

std::optional<std::string> OptionsPage::name() const {
  const Setting *setting = is_options_ ? setting_in(row_) : nullptr;
  return setting == nullptr ? std::nullopt : std::optional(setting->title);
}

std::optional<std::string> OptionsPage::value() const {
  const Setting *setting = is_options_ ? setting_in(row_) : nullptr;
  return setting == nullptr ? std::nullopt : std::optional(in_capitals(setting->choices.at(setting->chosen()).name()));
}

void OptionsPage::open_page(const NodePins &inputs) {
  is_options_ = inputs.flag(kIsOptions);
  if (!is_options_) {
    first_ = 0;
    return;
  }
  const std::int32_t selection = inputs.number(kSelection);
  first_ = std::clamp(first_, std::max(selection - kRowsInView + 1, 0), std::max(selection, 0));
}

void OptionsPage::press() {
  const Setting &setting = *setting_in(selected_);
  if (setting.act) {
    if (right_) {
      setting.act();
    }
    return;
  }
  // The game's own rows go round too.
  const std::size_t count = setting.choices.size();
  setting.choose((setting.chosen() + (right_ ? 1 : count - 1)) % count);
}

} // namespace sparks::kingdom_battle
