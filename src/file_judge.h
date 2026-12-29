#pragma once

#include "game_files.h"

#include <cstdint>
#include <filesystem>
#include <set>
#include <string>
#include <vector>

namespace sparks {

struct Title;

enum class FileRole : std::uint8_t { None, Keys, Game, Update, AddOn };

/// Tells by its content what a file the player chose is for. `keys` are the console's keys if known, else empty; only a
/// package without a ticket needs them. For `None`, `reason` says why in the player's words.
[[nodiscard]] FileRole
recognise(const std::filesystem::path &file, const std::filesystem::path &keys, std::string &reason);

/// The game an add-on is for; null for any other file.
[[nodiscard]] const Title *title_of_add_on(const std::filesystem::path &file);

/// The add-ons of the chosen game at the places, which are files or folders. One that is in two folders comes once.
[[nodiscard]] std::vector<std::filesystem::path> find_add_ons(const std::set<std::filesystem::path> &places,
                                                              const GameFiles &files);

/// Opens the three together. Returns what is wrong in the player's words, or nothing.
[[nodiscard]] std::string judge(const GameFiles &files);

} // namespace sparks
