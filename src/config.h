#pragma once

#include "chooser/trial.h"
#include "game_files.h"
#include "setup_screen.h"

#include "switchport/game/game.h"

#include <cstdint>
#include <filesystem>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace sparks {

struct OwnedGame;

/// The port's own name.
inline constexpr std::string_view kProduct = "Sparks of Hope: Revamped";

/// The command line asks for something the port does not know.
class BadArgument : public std::runtime_error {
public:
  using std::runtime_error::runtime_error;
};

/// Everything a run is told from outside, read once at start-up.
struct Config {
  /// `use` fills in what depends on the game that is played.
  switchport::GameOptions game;
  /// The files the command line names; the rest is empty.
  GameFiles named_files;
  /// The folders of the games' packages that the environment names, and the keys that open them.
  std::vector<std::filesystem::path> game_folders;
  std::filesystem::path key_file;
  /// The `word` of the title this run plays; empty when the player is to choose.
  std::string title;
  /// The player asked on the command line to choose the files again.
  bool choose_files = false;
  /// The player chooses the files in the port itself, and not in a launcher, which names them on the command line. Runs
  /// by tools count as a player's, so that they have the same menus.
  [[nodiscard]] bool asks_for_files() const {
    return !named_files.present();
  }
  /// Only the command line's explanation was asked for.
  bool help = false;
  /// RecompLauncher started the game from its full screen mode.
  bool big_picture = false;
  /// The saves of the first title.
  std::filesystem::path save_folder;
  /// Holds the saves, the options and the choice of files.
  std::filesystem::path data_folder;
  /// The log of this run; empty when it has no file.
  std::filesystem::path log_file;
  /// The player's own choices, `PlayerOptions`.
  std::filesystem::path options_file;
  /// The player's choice of game files, `GameFiles`.
  std::filesystem::path files_file;
  /// The lists that come with the port of what to translate in advance; empty when it cannot tell where it is.
  std::filesystem::path needed_folder;
  /// How many threads share the work of a picture, if a run is to have fewer than its title can use.
  std::optional<std::uint32_t> workers;
  std::uint16_t control_port = 0;
  /// For tests: where new versions are looked for; empty for GitHub.
  std::string release_server;
  std::optional<SetupTrial> setup_trial;
  std::optional<chooser::ChooserTrial> chooser_trial;

  /// Gives the game its files, folders and threads. Throws `std::runtime_error` naming what is wrong.
  void use(const OwnedGame &owned);
};

/// A run by tools, which shows nothing on the screen.
[[nodiscard]] bool is_hidden_run();

/// Reads the command line, the launcher's variables and the `SPARKS_*` ones, and sends a player's log to its file.
/// Throws `std::runtime_error` naming what is wrong.
[[nodiscard]] Config read_config(std::span<char *const> arguments);

} // namespace sparks
