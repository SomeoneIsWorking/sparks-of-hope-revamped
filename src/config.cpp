#include "config.h"

#include <lucent/config.h>

#include <algorithm>
#include <ranges>
#include <stdexcept>

namespace sparks {

namespace fs = std::filesystem;

namespace {

inline constexpr long kDefaultControlPort = 7391;

fs::path required_folder(std::string_view name, std::string_view what) {
  const std::string &value = lucent::config::text(name);
  if (value.empty() || !fs::is_directory(value)) {
    throw std::runtime_error("set SPARKS_" + std::string(name) + " to the folder of " + std::string(what));
  }
  return value;
}

std::vector<fs::path> find_packages(const fs::path &folder) {
  std::vector<fs::path> packages;
  for (const auto &entry : fs::directory_iterator(folder)) {
    const fs::path extension = entry.path().extension();
    if (extension == ".xci" || extension == ".nsp") {
      packages.push_back(entry.path());
    }
  }
  std::ranges::sort(packages);
  return packages;
}

} // namespace

Config read_config() {
  lucent::config::set_prefix("SPARKS_");
  Config config;
  config.game.packages = find_packages(required_folder("GAME_FOLDER", "the game's XCI and NSP files"));
  config.game.key_folder = required_folder("KEY_FOLDER", "prod.keys");
  config.game.save_folder = required_folder("SAVE_FOLDER", "the saves");
  if (const std::string &language = lucent::config::text("LANGUAGE"); !language.empty()) {
    config.game.language = language;
  }
  config.game.hidden = lucent::config::number("HIDDEN", 0) != 0;
  config.fullscreen = lucent::config::number("FULLSCREEN", 0) != 0;
  config.game.shader_folder = lucent::config::text("SHADER_FOLDER");
  for (const auto place : std::views::split(lucent::config::text("WATCH"), ',')) {
    if (!place.empty()) {
      config.game.watches.emplace_back(place.begin(), place.end());
    }
  }
  config.control_port = static_cast<std::uint16_t>(lucent::config::number("CONTROL_PORT", kDefaultControlPort));
  return config;
}

} // namespace sparks
