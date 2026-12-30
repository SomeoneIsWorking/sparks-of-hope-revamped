#include "kingdom_battle/quit_rows.h"

#include <kingdom_battle_symbols.hpp>

#include <utility>
namespace sparks::kingdom_battle {

using snowdrop::NodeChange;
using snowdrop::NodePins;

namespace {

namespace places = symbols::kingdom_battle;

/// The outputs of the inputs of a page.
inline constexpr std::size_t kRowCount = 2;
inline constexpr std::size_t kIsQuestion = 16;
inline constexpr std::size_t kIsOptions = 18;

/// Of a text on the screen.
inline constexpr std::size_t kWords = 23;

/// The row of the title that has a question of its own before it goes on.
inline constexpr std::int32_t kVersusMode = 1;
/// Between the rows of the title.
inline constexpr float kTitleRowLines = 100;

/// A graph, known by how many nodes it has.
struct NodeCount {
  std::size_t count;
};

/// Adds the changes of one graph.
class Graph {
public:
  Graph(std::vector<NodeChange> &changes, std::uint64_t base, NodeCount nodes)
      : changes_(changes), base_(base), nodes_(nodes.count) {}

  NodeChange &operator()(std::size_t node, std::uint64_t methods) {
    return changes_.emplace_back(
        NodeChange{.nodes = nodes_, .node = node, .methods = base_ + methods, .before = {}, .after = {}, .text = {}});
  }

private:
  std::vector<NodeChange> &changes_;
  std::uint64_t base_;
  std::size_t nodes_;
};

} // namespace

std::vector<NodeChange> QuitRows::changes(std::uint64_t base) {
  Changes changes;
  change_pause_menu(changes, base);
  change_add_on_pause_menu(changes, base);
  // moria/ui/graphs/pause_menu_generic.muigraph
  change_page(changes, {.nodes = 2690, .inputs = 1748, .row = 1961, .name = 1968}, base);
  // moria/ui/graphs/pause_menu_generic_new.muigraph
  change_page(changes, {.nodes = 2817, .inputs = 1806, .row = 2067, .name = 2074}, base);
  change_title(changes, base);
  return changes;
}

void QuitRows::change_pause_menu(Changes &changes, std::uint64_t base) {
  // moria/ui/graphs/pause_menu_manager.muigraph
  Graph add(changes, base, {877});
  // One of each for every state of the game: the console's menu has other rows in a battle than in a chapter.
  for (const std::size_t node : {293, 302, 323, 326, 327}) {
    add(node, places::node_array_count_methods).after = &add_a_row;
  }
  for (const std::size_t node : {345, 495, 508, 531, 598}) {
    add(node, places::node_set_int_methods).before = [this](NodePins &pins) {
      show_first_page(pins);
    };
  }
  add(783, places::node_subtract_int_methods).after = &find_options_row;
  for (const std::size_t node : {347, 482, 497, 498, 509, 534, 588, 589, 600, 601}) {
    add(node, places::node_multi_select_execute_methods).before = [this](NodePins &pins) {
      pause_.quit_chosen = pins.number(1) == pause_.own + 1;
      if (pause_.quit_chosen) {
        // The game's last row, whose question the port takes over.
        pins.show_number(1, pause_.own);
      }
    };
  }
  for (const std::size_t node : {464, 465, 466, 467, 468, 469, 470}) {
    add(node, places::node_loc_string_to_string_methods).text = [this] {
      return question();
    };
  }
  add(475, places::node_equal_int_methods).after = [this](NodePins &pins) {
    take_answer(pins);
  };
}

void QuitRows::change_add_on_pause_menu(Changes &changes, std::uint64_t base) {
  // moria/ui/graphs/dlc/dlc03/dlc03_pause_menu_manager.muigraph
  Graph add(changes, base, {957});
  for (const std::size_t node : {295, 299, 300}) {
    add(node, places::node_array_count_methods).after = &add_a_row;
  }
  for (const std::size_t node : {349, 558, 607}) {
    add(node, places::node_set_int_methods).before = [this](NodePins &pins) {
      show_first_page(pins);
    };
  }
  add(863, places::node_subtract_int_methods).after = &find_options_row;
  // The place of the chosen row in the list of names, from 0.
  for (const std::size_t node : {282, 283, 290}) {
    add(node, places::node_subtract_int_methods).after = [this](NodePins &pins) {
      pause_.quit_chosen = pins.number(0) == pause_.own;
      if (pause_.quit_chosen) {
        pins.set_number(0, pause_.own - 1);
      }
    };
  }
  add(531, places::node_loc_string_to_string_methods).text = [this] {
    return question();
  };
  add(537, places::node_equal_int_methods).after = [this](NodePins &pins) {
    take_answer(pins);
  };
}

void QuitRows::change_page(Changes &changes, const Page &page, std::uint64_t base) {
  Graph add(changes, base, {page.nodes});
  add(page.inputs, places::node_inputs_methods).after = [this](NodePins &pins) {
    // Other menus draw this page too.
    const bool is_menu = std::exchange(first_page_, false) && !pins.flag(kIsQuestion) && !pins.flag(kIsOptions);
    quit_row_ = is_menu && pins.number(kRowCount) == pause_.own + 1 ? pause_.own : -1;
  };
  add(page.row, places::node_loop_index_methods).after = [this](NodePins &pins) {
    row_ = pins.number(0);
  };
  add(page.name, places::node_select_string_methods).text = [this] {
    return row_ == quit_row_ ? std::optional<std::string>(QuitEntry::kName) : std::nullopt;
  };
}

void QuitRows::change_title(Changes &changes, std::uint64_t base) {
  // moria/ui/graphs/mainmenu/startpage.muigraph
  Graph add(changes, base, {1339});
  add(752, places::node_array_count_methods).after = [this](NodePins &pins) {
    title_.own = pins.number(0);
    add_a_row(pins);
  };
  add(853, places::node_loop_index_methods).after = [this](NodePins &pins) {
    title_row_ = pins.number(0);
  };
  add(994, places::node_graphics_text_methods).before = [this](NodePins &pins) {
    if (title_row_ == title_.own) {
      pins.show_text(kWords, QuitEntry::kName);
    }
  };
  // The list ends at the edge of the screen, so all of it moves.
  const auto make_room = [](NodePins &pins) {
    pins.move_up(kTitleRowLines);
  };
  add(845, places::node_add_float2_methods).after = make_room;
  add(768, places::node_multi_add_float2_methods).after = make_room;
  add(1003, places::node_multi_add_float2_methods).after = make_room;

  add(753, places::node_array_select_methods).before = [this](NodePins &pins) {
    title_.quit_chosen = pins.number(2) == title_.own;
  };
  // Versus Mode asks before it starts: its question becomes the port's.
  add(1145, places::node_title_row_execute_methods).before = [this](NodePins &pins) {
    if (title_.quit_chosen) {
      pins.show_number(1, kVersusMode);
    }
  };
  // Whether to ask, and whether the question has been there long enough to be answered.
  const auto say_yes = [this](NodePins &pins) {
    if (title_.quit_chosen) {
      pins.set_flag(0, true);
    }
  };
  add(1156, places::node_and_methods).after = say_yes;
  add(728, places::node_less_float_methods).after = say_yes;
  add(1169, places::node_loc_string_to_string_methods).text = [this] {
    return title_.quit_chosen ? std::optional<std::string>(QuitEntry::kQuestion) : std::nullopt;
  };
  add(1166, places::node_and_methods).after = [this](NodePins &pins) {
    if (title_.quit_chosen && pins.flag(0)) {
      pins.set_flag(0, false);
      entry_.quit();
    }
  };
  // moria/ui/graphs/new_dlcs_popup.muigraph
  Graph(changes, base, {724})(668, places::node_graphics_text_methods).before = [this](NodePins &pins) {
    if (title_.quit_chosen) {
      pins.show_text(kWords, QuitEntry::kButton);
    }
  };
}

void QuitRows::show_first_page(const NodePins &count) {
  pause_.own = count.number(1) - 1;
  first_page_ = true;
}

void QuitRows::add_a_row(NodePins &pins) {
  pins.set_number(0, pins.number(0) + 1);
}

void QuitRows::find_options_row(NodePins &pins) {
  // The game takes it to be the last but one.
  pins.set_number(0, pins.number(0) - 1);
}

std::optional<std::string> QuitRows::question() const {
  return pause_.quit_chosen ? std::optional<std::string>(QuitEntry::kQuestionInGame) : std::nullopt;
}

void QuitRows::take_answer(NodePins &pins) {
  if (pause_.quit_chosen && pins.flag(0)) {
    pins.set_flag(0, false);
    entry_.quit();
  }
}

} // namespace sparks::kingdom_battle
