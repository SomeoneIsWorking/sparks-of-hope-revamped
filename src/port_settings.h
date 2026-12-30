#pragma once

#include "files_request.h"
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
  /// For a button, which has one choice with the words of its state: what a press does, and the name of that. `choose`
  /// is not used then.
  std::function<void()> act;
  std::function<std::string()> action;
};

/// All of them, in the order menus show them. `languages` are the console's names of those to choose
/// from, none for a game that has a menu for them. All else outlives the settings; without `updates` none speaks of new
/// versions, without `files` none of game files.
[[nodiscard]] std::vector<Setting>
port_settings(PlayerOptions &options, std::span<const std::string> languages, Updates *updates, FilesRequest *files);

} // namespace sparks
