#include "config.h"

#include "engine_workers.h"

#include <lucent/config.h>
#include <lucent/platform.h>

#include <algorithm>
#include <optional>
#include <ranges>
#include <stdexcept>

namespace sparks {

namespace fs = std::filesystem;

namespace {

inline constexpr std::string_view kPrefix = "SPARKS_";
inline constexpr std::string_view kDataFolder = "sparks-of-hope-revamped";

fs::path required_folder(std::string_view name, std::string_view what) {
  const std::string &value = lucent::config::text(name);
  if (value.empty() || !fs::is_directory(value)) {
    throw std::runtime_error("set SPARKS_" + std::string(name) + " to the folder of " + std::string(what));
  }
  return value;
}

/// The folder the settings name, otherwise the one in the player's data folder.
fs::path find_save_folder() {
  if (!lucent::config::text("SAVE_FOLDER").empty()) {
    return required_folder("SAVE_FOLDER", "the saves");
  }
  const std::optional<fs::path> data = lucent::platform::user_data_directory(kDataFolder);
  if (!data) {
    throw std::runtime_error("no folder for the saves: set SPARKS_SAVE_FOLDER");
  }
  fs::path saves = *data / "saves";
  if (std::string error; !lucent::platform::ensure_user_data_directory(saves, error)) {
    throw std::runtime_error("the save folder cannot be made: " + error);
  }
  return saves;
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

bool is_hidden_run() {
  lucent::config::set_prefix(kPrefix);
  return lucent::config::number("HIDDEN", 0) != 0;
}

Config read_config() {
  lucent::config::set_prefix(kPrefix);
  Config config;
  config.game.packages = find_packages(required_folder("GAME_FOLDER", "the game's XCI and NSP files"));
  config.game.key_folder = required_folder("KEY_FOLDER", "prod.keys");
  config.game.save_folder = find_save_folder();
  if (const std::string &language = lucent::config::text("LANGUAGE"); !language.empty()) {
    config.game.language = language;
  }
  config.game.hidden = is_hidden_run();
  config.fullscreen = lucent::config::number("FULLSCREEN", 0) != 0;
  config.game.shader_folder = lucent::config::text("SHADER_FOLDER");
  for (const auto place : std::views::split(lucent::config::text("WATCH"), ',')) {
    if (!place.empty()) {
      config.game.watches.emplace_back(place.begin(), place.end());
    }
  }
  config.control_port = static_cast<std::uint16_t>(lucent::config::number("CONTROL_PORT", 0));
  config.frame_limit = static_cast<float>(lucent::config::number("FRAME_LIMIT", 60));
  if (config.frame_limit < 30) {
    throw std::runtime_error("SPARKS_FRAME_LIMIT is at least 30");
  }
  config.game.cores = static_cast<std::uint32_t>(lucent::config::number("WORKERS", kMostWorkers));
  if (config.game.cores < kConsoleWorkers || config.game.cores > kMostWorkers) {
    throw std::runtime_error("SPARKS_WORKERS is 3 or 4");
  }
  return config;
}

} // namespace sparks
