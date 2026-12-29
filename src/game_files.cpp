#include "game_files.h"

#include "file_judge.h"

#include <lucent/log.h>
#include <lucent/platform.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <fstream>
#include <functional>
#include <ranges>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>

namespace sparks {

namespace fs = std::filesystem;

namespace {

struct Line {
  std::string_view name;
  fs::path GameFiles::*file;
};
constexpr std::array kLines{Line{.name = "keys", .file = &GameFiles::keys},
                            Line{.name = "game", .file = &GameFiles::game},
                            Line{.name = "update", .file = &GameFiles::update}};
constexpr std::string_view kTitleLine = "title";
constexpr std::string_view kAddOnsLine = "add-ons";
/// No name of a file holds it on Windows.
constexpr char kBetweenAddOns = '|';

} // namespace

std::vector<fs::path> GameFiles::missing() const {
  std::vector<fs::path> gone;
  for (const Line &line : kLines) {
    if (std::error_code unreadable; !fs::is_regular_file(this->*line.file, unreadable)) {
      gone.push_back(this->*line.file);
    }
  }
  return gone;
}

std::vector<KeptGame> read_kept_games(const fs::path &from) {
  std::vector<KeptGame> games;
  std::set<std::string, std::less<>> seen;
  std::ifstream input(from);
  for (std::string text; std::getline(input, text);) {
    const std::size_t separator = text.find('=');
    if (separator == std::string::npos) {
      continue;
    }
    const std::string name = text.substr(0, separator);
    const std::string value = text.substr(separator + 1);
    // A line that comes again belongs to the next game.
    if (games.empty() || seen.contains(name)) {
      games.emplace_back();
      seen.clear();
    }
    seen.insert(name);
    if (const auto line = std::ranges::find(kLines, name, &Line::name); line != kLines.end()) {
      games.back().files.*line->file = fs::path(value);
    } else if (name == kTitleLine) {
      games.back().title = value;
    } else if (name == kAddOnsLine) {
      for (const auto place : std::views::split(value, kBetweenAddOns)) {
        games.back().files.add_ons.emplace_back(std::string(place.begin(), place.end()));
      }
    }
  }
  return games;
}

void keep_games(std::span<const KeptGame> games, const fs::path &to) {
  std::string text;
  for (const KeptGame &game : games) {
    text.append(kTitleLine).append("=").append(game.title).append("\n");
    for (const Line &line : kLines) {
      text.append(line.name).append("=").append((game.files.*line.file).string()).append("\n");
    }
    if (!game.files.add_ons.empty()) {
      text.append(kAddOnsLine);
      char before = '=';
      for (const fs::path &place : game.files.add_ons) {
        text.append(1, before).append(place.string());
        before = kBetweenAddOns;
      }
      text.append("\n");
    }
  }
  if (std::string error; !lucent::platform::write_file_atomically(to, text, error)) {
    throw std::runtime_error("the choice of files cannot be kept: " + error);
  }
}

bool is_package_named(const fs::path &file, std::string_view form) {
  const std::string extension = file.extension().string();
  return extension.starts_with(form) && (extension.size() == form.size() || extension[form.size()] == '_');
}

std::vector<fs::path> packages_in(const fs::path &folder) {
  std::vector<fs::path> packages;
  for (const auto &entry : fs::directory_iterator(folder)) {
    if (is_package_named(entry.path(), ".xci") || is_package_named(entry.path(), ".nsp")) {
      packages.push_back(entry.path());
    }
  }
  std::ranges::sort(packages);
  return packages;
}

std::vector<fs::path> packages_of(const GameFiles &files) {
  std::set places{files.game.parent_path(), files.update.parent_path()};
  places.insert(files.add_ons.begin(), files.add_ons.end());
  const std::vector<fs::path> add_ons = find_add_ons(places, files);
  std::vector<fs::path> packages{files.game, files.update};
  packages.insert(packages.end(), add_ons.begin(), add_ons.end());
  lucent::info("files", "{} add-ons found in {} places", add_ons.size(), places.size());
  return packages;
}

} // namespace sparks
