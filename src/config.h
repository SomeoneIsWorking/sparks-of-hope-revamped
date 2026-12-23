#pragma once

#include "game_files.h"
#include "setup_screen.h"

#include "switchport/game/game.h"

#include <cstdint>
#include <filesystem>
#include <optional>
#include <span>
#include <string>

namespace sparks {

/// Everything a run is told from outside, read once at start-up.
struct Config {
  /// Without packages when neither the command line nor the environment names them.
  switchport::GameOptions game;
  /// The files the command line names; the rest is empty.
  GameFiles named_files;
  /// The player asked on the command line to choose the files again.
  bool choose_files = false;
  /// Only the command line's explanation was asked for.
  bool help = false;
  /// RecompLauncher started the game from its full screen mode.
  bool big_picture = false;
  /// Holds the saves, the options and the choice of files.
  std::filesystem::path data_folder;
  /// The player's own choices, `PlayerOptions`.
  std::filesystem::path options_file;
  /// The player's choice of game files, `GameFiles`.
  std::filesystem::path files_file;
  std::uint16_t control_port = 0;
  /// For tests: where new versions are looked for; empty for GitHub.
  std::string release_server;
  /// For tests: a controller of SDL's that the control channel moves.
  bool virtual_pad = false;
  std::optional<SetupTrial> setup_trial;
};

/// A run by tools, which shows nothing on the screen.
[[nodiscard]] bool is_hidden_run();

/// Reads the command line, the launcher's variables and the `SPARKS_*` ones, and sends a player's log to its file.
/// Throws `std::runtime_error` naming what is wrong.
[[nodiscard]] Config read_config(std::span<char *const> arguments);

} // namespace sparks
