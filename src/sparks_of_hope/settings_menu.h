#pragma once

#include "data_pages.h"
#include "game_text.h"
#include "port_settings.h"
#include "script_choices.h"
#include "script_nodes.h"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace sparks::sparks_of_hope {

/// Adds the port's settings to the game's own settings screen. See docs/settings-menu.md.
class SettingsMenu {
public:
  /// Throws `std::invalid_argument` for more entries than the game has identities left.
  explicit SettingsMenu(std::vector<Setting> entries);
  SettingsMenu(const SettingsMenu &) = delete;
  SettingsMenu &operator=(const SettingsMenu &) = delete;

  /// What the game's list of settings, its words and its scripts need, for their owners. `base` is where the program
  /// is.
  [[nodiscard]] std::vector<DataPages::Rule> list_rules() const;
  [[nodiscard]] GameText::Texts texts() const;
  [[nodiscard]] std::vector<ScriptChoices::Enum> choices(std::uint64_t base);

private:
  /// Where an output of a node of the game's scripts leads: up to six nodes and their inputs.
  struct Wires {
    ScriptNodes::Wire first;
    std::uint8_t others[20] = {};
    std::uint16_t count = 1;
    std::uint8_t unused[5] = {};
    std::uint8_t flags = 0;
  };
  static_assert(sizeof(Wires) == 0x20);

  void add_entries(std::span<char> page, Setting::Section section) const;
  /// The entries of a section as the game's list writes them.
  [[nodiscard]] std::string written(Setting::Section section) const;
  /// The entry that uses the identity at a place of the game's list, if any does.
  [[nodiscard]] const Setting *entry_at(std::uint32_t place) const;
  void show_value(const ScriptChoices::Choice &choice);
  [[nodiscard]] ScriptChoices::Next press(const ScriptChoices::Choice &choice);
  /// What the prompt for a press on a button says; empty for the game's own.
  [[nodiscard]] std::string prompt() const;
  /// Sets back a section of the port when the game does so with its own.
  void reset(const ScriptChoices::Choice &choice) const;

  std::vector<Setting> entries_;
  Wires changed_;
  /// The button on the screen, null for the game's own.
  std::atomic<const Setting *> button_ = nullptr;
};

} // namespace sparks::sparks_of_hope
