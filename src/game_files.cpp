#include "game_files.h"

#include "file_judge.h"

#include <lucent/log.h>
#include <lucent/platform.h>

#include <algorithm>
#include <array>
#include <fstream>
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

void add_add_ons(const fs::path &folder, std::vector<fs::path> &packages) {
  std::error_code unreadable;
  std::vector<fs::path> found;
  for (const auto &entry : fs::directory_iterator(folder, unreadable)) {
    if (is_package_named(entry.path(), ".nsp") && entry.is_regular_file(unreadable) &&
        std::ranges::find(packages, entry.path()) == packages.end() && is_add_on(entry.path())) {
      found.push_back(entry.path());
    }
  }
  std::ranges::sort(found);
  packages.insert(packages.end(), found.begin(), found.end());
}

} // namespace

bool GameFiles::present() const {
  return std::ranges::all_of(kLines, [this](const Line &line) {
    std::error_code unreadable;
    return fs::is_regular_file(this->*line.file, unreadable);
  });
}

GameFiles read_game_files(const fs::path &from) {
  GameFiles files;
  std::ifstream input(from);
  for (std::string text; std::getline(input, text);) {
    const std::size_t separator = text.find('=');
    const auto line = std::ranges::find(kLines, std::string_view(text).substr(0, separator), &Line::name);
    if (separator != std::string::npos && line != kLines.end()) {
      files.*line->file = fs::path(text.substr(separator + 1));
    }
  }
  return files;
}

void keep_game_files(const GameFiles &files, const fs::path &to) {
  std::string text;
  for (const Line &line : kLines) {
    text.append(line.name).append("=").append((files.*line.file).string()).append("\n");
  }
  if (std::string error; !lucent::platform::write_file_atomically(to, text, error)) {
    throw std::runtime_error("the choice of files cannot be kept: " + error);
  }
}

bool is_package_named(const fs::path &file, std::string_view form) {
  const std::string extension = file.extension().string();
  return extension.starts_with(form) && (extension.size() == form.size() || extension[form.size()] == '_');
}

std::vector<fs::path> packages_of(const GameFiles &files) {
  std::vector<fs::path> packages{files.game, files.update};
  add_add_ons(files.game.parent_path(), packages);
  if (files.update.parent_path() != files.game.parent_path()) {
    add_add_ons(files.update.parent_path(), packages);
  }
  lucent::info("files", "{} add-ons beside the game", packages.size() - 2);
  return packages;
}

} // namespace sparks
