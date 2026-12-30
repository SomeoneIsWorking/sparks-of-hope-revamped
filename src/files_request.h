#pragma once

#include <atomic>

namespace sparks {

/// The player wants to choose game files while a game runs. The game's threads ask, the main loop opens the window.
class FilesRequest {
public:
  void ask() {
    asked_ = true;
  }
  /// Whether it was asked for since the last call.
  [[nodiscard]] bool take() {
    return asked_.exchange(false);
  }

private:
  std::atomic<bool> asked_ = false;
};

} // namespace sparks
