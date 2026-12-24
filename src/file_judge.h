#pragma once

#include "game_files.h"

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace sparks {

enum class FileRole : std::uint8_t { None, Keys, Game, Update };

/// Tells by its content what a file the player chose is for. `keys` are the console's keys if known, else empty; only a
/// package without a ticket needs them. For `None`, `reason` says why in the player's words.
[[nodiscard]] FileRole
recognise(const std::filesystem::path &file, const std::filesystem::path &keys, std::string &reason);

/// The packages in a folder that are add-ons of the chosen game, by name.
[[nodiscard]] std::vector<std::filesystem::path> add_ons_beside(const std::filesystem::path &folder,
                                                                const GameFiles &files);

/// Opens the three together. Returns what is wrong in the player's words, or nothing.
[[nodiscard]] std::string judge(const GameFiles &files);

} // namespace sparks
