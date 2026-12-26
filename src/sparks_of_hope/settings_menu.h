#pragma once

#include "data_pages.h"
#include "game_text.h"
#include "port_settings.h"
#include "script_nodes.h"

#include "switchport/cpu/core.h"
#include "switchport/game/game.h"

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
  SettingsMenu(switchport::Game &game, std::vector<Setting> entries);
  SettingsMenu(const SettingsMenu &) = delete;
  SettingsMenu &operator=(const SettingsMenu &) = delete;

  /// What the game's list of settings and its words need, for their owners.
  [[nodiscard]] std::vector<DataPages::Rule> list_rules() const;
  [[nodiscard]] GameText::Texts texts() const;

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

  /// Which output of a node its script goes on with, and how many pins the node has.
  struct Chosen {
    std::size_t pin;
    std::size_t pins;
  };

  void add_entries(std::span<char> page, Setting::Section section) const;
  /// The entries of a section as the game's list writes them.
  [[nodiscard]] std::string written(Setting::Section section) const;
  /// The entry that uses the identity at a place of the game's list, if any does.
  [[nodiscard]] const Setting *entry_at(std::uint32_t place) const;
  void pick_value(const switchport::cpu::Core &core);
  /// When the port answers a press, x9 is 1 and x20 says where the script goes on, 0 for nowhere.
  void press(switchport::cpu::Core &core);
  /// What the prompt for a press on a button says; empty for the game's own.
  [[nodiscard]] std::string prompt() const;
  /// Sets back a section of the port when the game does so with its own.
  void reset(std::uint64_t pins, const Chosen &output) const;

  std::vector<Setting> entries_;
  Wires changed_;
  /// The button on the screen, null for the game's own.
  std::atomic<const Setting *> button_ = nullptr;
  /// The method table of the script type that lists the identities.
  std::uint64_t identities_ = 0;
};

} // namespace sparks::sparks_of_hope
