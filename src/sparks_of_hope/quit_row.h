#pragma once

#include "data_pages.h"
#include "game_text.h"
#include "port_settings.h"
#include "quit_entry.h"
#include "script_choices.h"

#include <atomic>
#include <chrono>
#include <cstdint>
#include <span>

namespace sparks::sparks_of_hope {

/// Adds a row that ends the game to its pause menu, and a card for the settings screen, which the title leads to as
/// well. See docs/quit-entry.md.
class QuitRow {
public:
  explicit QuitRow(QuitEntry &entry) : entry_(entry) {}

  /// What the game's lists, its words and its scripts need, for their owners. `base` is where the program is.
  [[nodiscard]] static DataPages::Rule list_rule();
  [[nodiscard]] GameText::Texts texts() const;
  [[nodiscard]] ScriptChoices::Enum choices(std::uint64_t base);

  /// The card. The first press asks, a second one soon after ends the game. This has to outlive it.
  [[nodiscard]] Setting card();

private:
  using Clock = std::chrono::steady_clock;

  [[nodiscard]] bool asks() const;
  void press();
  static void add_rows(std::span<char> page);

  QuitEntry &entry_;
  /// Whether the question on the screen is that of the port's row.
  std::atomic<bool> own_question_ = false;
  /// Until when a second press counts.
  std::atomic<Clock::time_point> asked_until_ = Clock::time_point();
};

} // namespace sparks::sparks_of_hope
