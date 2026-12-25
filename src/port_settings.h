#pragma once

#include "player_options.h"
#include "updates.h"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <span>
#include <string>
#include <vector>

namespace sparks {

/// One of the port's settings as a game's own menu shows it. The functions run on the game's threads.
struct Setting {
  /// What it is about, for a menu with parts.
  enum class Section : std::uint8_t { Controls, Interface };

  /// The words are made each time they are shown.
  struct Choice {
    std::function<std::string()> name;
    std::function<std::string()> description;
  };

  Section section = Section::Interface;
  std::string title;
  std::vector<Choice> choices;
  std::function<std::size_t()> chosen;
  std::function<void(std::size_t)> choose;
  std::function<void()> reset;
  /// For a setting whose choices are states instead: what a press to the right does. `choose` is not used then.
  std::function<void()> act;
};

/// All of them, in the order menus show them. `languages` are the console's names of those the game has. `options` and
/// `updates` outlive the settings; without `updates` none speaks of new versions.
[[nodiscard]] std::vector<Setting>
port_settings(PlayerOptions &options, std::span<const std::string> languages, Updates *updates);

} // namespace sparks
