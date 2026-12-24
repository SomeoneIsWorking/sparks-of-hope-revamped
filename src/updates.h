#pragma once

#include <self_update/self_update.h>

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>

namespace sparks {

/// New versions of the port: finding one, installing it, starting it. See docs/updates.md.
class Updates {
public:
  /// The menu reads its words again only for another choice, so what it shows goes back and forth between two.
  static constexpr std::size_t kPages = 2;

  /// `state_folder` exists. `server` is empty for GitHub.
  Updates(std::filesystem::path state_folder, const std::string &server);

  /// Asks for a newer version unless that happened today; for release packages only.
  void look_quietly();
  /// The next step from the present state: looking, installing, or closing for the new version.
  void advance();

  /// Which of the two choices has the words of the present state. For one thread at a time.
  [[nodiscard]] std::size_t page();
  [[nodiscard]] std::string name() const;
  [[nodiscard]] std::string description() const;
  /// The player wants the game to close and the new version to start.
  [[nodiscard]] bool wants_restart() const {
    return restart_;
  }

private:
  self_update::Updater updater_;
  std::atomic<bool> restart_ = false;
  self_update::Step shown_ = self_update::Step::Idle;
  std::size_t page_ = 0;
};

[[nodiscard]] std::string_view port_version();

/// The first call of the program. A value is the exit code to end with at once.
[[nodiscard]] std::optional<int> begin_updates(int count, char **arguments);

} // namespace sparks
