#include "game_files.h"

#include "file_judge.h"

#include <lucent/log.h>
#include <lucent/platform.h>

#include <algorithm>
#include <array>
#include <fstream>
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
  for (const fs::path &folder : std::set{files.game.parent_path(), files.update.parent_path()}) {
    const std::vector<fs::path> add_ons = add_ons_beside(folder, files);
    packages.insert(packages.end(), add_ons.begin(), add_ons.end());
  }
  lucent::info("files", "{} add-ons beside the game", packages.size() - 2);
  return packages;
}

} // namespace sparks
