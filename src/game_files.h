#pragma once

#include <filesystem>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace sparks {

/// Where the player's own files of one game are. They are read there and never copied.
struct GameFiles {
  std::filesystem::path keys;
  std::filesystem::path game;
  std::filesystem::path update;
  /// Add-ons, or folders of them, that do not lie beside the game or its update.
  std::vector<std::filesystem::path> add_ons;

  /// Those that are not there, or not named, which gives an empty path.
  [[nodiscard]] std::vector<std::filesystem::path> missing() const;
  [[nodiscard]] bool present() const {
    return missing().empty();
  }
};

/// The files of a game the player chose before.
struct KeptGame {
  /// The title's `word`; empty when an earlier version of the port kept the choice.
  std::string title;
  GameFiles files;
};

/// The choices kept from earlier runs, one for each game.
[[nodiscard]] std::vector<KeptGame> read_kept_games(const std::filesystem::path &from);
/// Throws `std::runtime_error` when the file cannot be written.
void keep_games(std::span<const KeptGame> games, const std::filesystem::path &to);

/// Whether a file is named as a package of the form ".xci" or ".nsp"; a checksum may follow, as in ".nsp_c04fcbeb".
[[nodiscard]] bool is_package_named(const std::filesystem::path &file, std::string_view form);

/// The packages in a folder, in the order of their names.
[[nodiscard]] std::vector<std::filesystem::path> packages_in(const std::filesystem::path &folder);
/// The game, its update and the add-ons of the game: those beside either, and those of `GameFiles::add_ons`.
[[nodiscard]] std::vector<std::filesystem::path> packages_of(const GameFiles &files);

} // namespace sparks
