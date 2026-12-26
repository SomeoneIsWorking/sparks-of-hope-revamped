#pragma once

#include <atomic>
#include <string_view>

namespace sparks {

/// The entry for leaving the game that the port adds to the menus of both games: its words, and whether the player took
/// it. The game's threads ask, the main loop ends the program as for a closed window.
class QuitEntry {
public:
  static constexpr std::string_view kName = "QUIT GAME";
  static constexpr std::string_view kButton = "QUIT";
  static constexpr std::string_view kQuestion = "Do you really want to quit the game?";
  /// For a menu in the middle of the game.
  static constexpr std::string_view kQuestionInGame =
      "Do you really want to quit the game? Everything since the last save is lost.";

  void quit() {
    wanted_ = true;
  }
  [[nodiscard]] bool wanted() const {
    return wanted_;
  }

private:
  std::atomic<bool> wanted_ = false;
};

} // namespace sparks
