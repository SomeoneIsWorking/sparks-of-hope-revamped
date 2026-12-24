#pragma once

#include <filesystem>
#include <string_view>
#include <vector>

namespace sparks {

/// Where the player's own files are. They are read there and never copied.
struct GameFiles {
  std::filesystem::path keys;
  std::filesystem::path game;
  std::filesystem::path update;

  /// All three are named and still there.
  [[nodiscard]] bool present() const;
};

/// The choice kept from an earlier run; names nothing when there is none.
[[nodiscard]] GameFiles read_game_files(const std::filesystem::path &from);
/// Throws `std::runtime_error` when the file cannot be written.
void keep_game_files(const GameFiles &files, const std::filesystem::path &to);

/// Whether a file is named as a package of the form ".xci" or ".nsp"; a checksum may follow, as in ".nsp_c04fcbeb".
[[nodiscard]] bool is_package_named(const std::filesystem::path &file, std::string_view form);

/// The game, its update and the add-ons of the game that lie beside either.
[[nodiscard]] std::vector<std::filesystem::path> packages_of(const GameFiles &files);

} // namespace sparks
