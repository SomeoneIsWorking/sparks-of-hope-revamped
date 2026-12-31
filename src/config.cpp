#include "config.h"

#include "game_library.h"
#include "title.h"

#include <lucent/config.h>
#include <lucent/log.h>
#include <lucent/platform.h>

#include <SDL3/SDL_filesystem.h>

#include <algorithm>
#include <cstdlib>
#include <format>
#include <optional>
#include <ranges>
#include <stdexcept>
#include <string>
#include <string_view>

namespace sparks {

namespace fs = std::filesystem;

namespace {

inline constexpr std::string_view kPrefix = "SPARKS_";
inline constexpr std::string_view kDataFolder = "sparks-of-hope-revamped";
inline constexpr std::uint64_t kMostLogBytes = 32U << 20U;
#ifdef _WIN32
inline constexpr char kPathSeparator = ';';
#else
inline constexpr char kPathSeparator = ':';
#endif

std::string_view variable(const char *name) {
  const char *value = std::getenv(name);
  return value == nullptr ? std::string_view() : std::string_view(value);
}

fs::path required_folder(std::string_view name, std::string_view what) {
  const std::string &value = lucent::config::text(name);
  if (value.empty() || !fs::is_directory(value)) {
    throw std::runtime_error("set SPARKS_" + std::string(name) + " to the folder of " + std::string(what));
  }
  return value;
}

/// Where everything the port writes goes under RecompLauncher; empty otherwise.
fs::path launcher_folder() {
  const char *folder = std::getenv("RECOMPLAUNCHER_DATA");
  return folder == nullptr ? fs::path() : fs::path(folder);
}

fs::path make_folder(const fs::path &folder, std::string_view what) {
  if (std::string error; !lucent::platform::ensure_user_data_directory(folder, error)) {
    throw std::runtime_error("the folder of " + std::string(what) + " cannot be made: " + error);
  }
  return folder;
}

/// The folder the settings name, otherwise the one in the player's data folder.
fs::path find_save_folder() {
  if (!lucent::config::text("SAVE_FOLDER").empty()) {
    return required_folder("SAVE_FOLDER", "the saves");
  }
  if (const fs::path folder = launcher_folder(); !folder.empty()) {
    return make_folder(folder / "saves", "the saves");
  }
  const std::optional<fs::path> data = lucent::platform::user_data_directory(kDataFolder);
  if (!data) {
    throw std::runtime_error("no folder for the saves: set SPARKS_SAVE_FOLDER");
  }
  return make_folder(*data / "saves", "the saves");
}

/// Sends the log to a file of its own, which it returns, and keeps the one before it.
fs::path open_log() {
  lucent::platform::Environment environment{};
  environment.home = variable("HOME");
  environment.xdg_state_home = variable("XDG_STATE_HOME");
  environment.local_appdata = variable("LOCALAPPDATA");
  const std::optional<fs::path> state = launcher_folder().empty()
                                            ? lucent::platform::resolve_state_directory(kDataFolder, environment)
                                            : launcher_folder() / "logs";
  if (!state) {
    return {};
  }
  fs::path log = make_folder(*state, "the logs") / "game.log";
  if (std::error_code none; fs::exists(log, none)) {
    fs::rename(log, *state / "previous.log");
  }
  lucent::set_log_outputs({.file = log.string(), .max_bytes = kMostLogBytes});
  return log;
}

/// "--game=/path" or "--game /path": the value, if the first argument is of that name. Takes a value of its own away.
std::optional<std::string_view> value_of(std::span<char *const> &arguments, std::string_view name) {
  const std::string_view argument = arguments.front();
  if (argument == name) {
    if (arguments.size() < 2) {
      throw BadArgument(std::format("{} needs a value; --help lists them", name));
    }
    arguments = arguments.subspan(1);
    return arguments.front();
  }
  if (!argument.starts_with(name) || argument.substr(name.size(), 1) != "=") {
    return std::nullopt;
  }
  return argument.substr(name.size() + 1);
}

void read_arguments(std::span<char *const> arguments, Config &config) {
  for (; !arguments.empty(); arguments = arguments.subspan(1)) {
    const std::string_view argument = arguments.front();
    if (const auto game = value_of(arguments, "--game")) {
      config.named_files.game = *game;
    } else if (const auto update = value_of(arguments, "--update")) {
      config.named_files.update = *update;
    } else if (const auto keys = value_of(arguments, "--keys")) {
      config.named_files.keys = *keys;
    } else if (const auto add_on = value_of(arguments, "--add-on")) {
      config.named_files.add_ons.emplace_back(*add_on);
    } else if (const auto title = value_of(arguments, "--title")) {
      config.title = *title;
    } else if (argument == "--choose-files") {
      config.choose_files = true;
    } else if (argument == "--help") {
      config.help = true;
    } else {
      throw BadArgument("unknown argument " + std::string(argument) + "; --help lists them");
    }
  }
}

std::optional<SetupTrial> read_setup_trial() {
  const std::string &picture = lucent::config::text("SETUP_PICTURE");
  if (picture.empty()) {
    return std::nullopt;
  }
  SetupTrial trial;
  trial.picture = picture;
  for (const auto file : std::views::split(lucent::config::text("SETUP_FILES"), ':')) {
    if (!file.empty()) {
      trial.chosen.emplace_back(std::string(file.begin(), file.end()));
    }
  }
  trial.width = static_cast<int>(lucent::config::number("SETUP_WIDTH", trial.width));
  trial.height = static_cast<int>(lucent::config::number("SETUP_HEIGHT", trial.height));
  return trial;
}

/// "left,shot,start,60" in SPARKS_CHOOSER_STEPS, with a folder for the pictures.
std::optional<chooser::ChooserTrial> read_chooser_trial() {
  const std::string &steps = lucent::config::text("CHOOSER_STEPS");
  if (steps.empty()) {
    return std::nullopt;
  }
  chooser::ChooserTrial trial;
  trial.folder = required_folder("CHOOSER_FOLDER", "the pictures of the choice of games");
  for (const auto step : std::views::split(steps, ',')) {
    trial.steps.emplace_back(step.begin(), step.end());
  }
  trial.width = static_cast<int>(lucent::config::number("CHOOSER_WIDTH", trial.width));
  trial.height = static_cast<int>(lucent::config::number("CHOOSER_HEIGHT", trial.height));
  return trial;
}

/// The folders SPARKS_GAME_FOLDER names, one or one for each game, parted as in PATH.
std::vector<fs::path> read_game_folders() {
  std::vector<fs::path> folders;
  for (const auto part : std::views::split(lucent::config::text("GAME_FOLDER"), kPathSeparator)) {
    const fs::path folder(std::string(part.begin(), part.end()));
    if (!fs::is_directory(folder)) {
      throw std::runtime_error(
          "set SPARKS_GAME_FOLDER to the folder of the game's XCI and NSP files, or to one for each game");
    }
    folders.push_back(folder);
  }
  return folders;
}

} // namespace

void Config::use(const OwnedGame &owned) {
  const Title &title = *owned.title;
  game.key_file = owned.key_file;
  game.packages = owned.packages;
  if (title.folder.empty()) {
    game.save_folder = save_folder;
  } else {
    game.save_folder = make_folder(data_folder / title.folder / "saves", "the saves");
  }
  game.history_folder = data_folder / title.folder / "history";
  if (!needed_folder.empty()) {
    game.shipped_history_folder = needed_folder / title.folder;
  }
  game.cores = workers.value_or(title.most_workers);
  if (game.cores < kConsoleWorkers || game.cores > title.most_workers) {
    throw std::runtime_error(
        std::format("SPARKS_WORKERS is {} to {} for {}", kConsoleWorkers, title.most_workers, title.name));
  }
}

bool is_hidden_run() {
  lucent::config::set_prefix(kPrefix);
  return lucent::config::number("HIDDEN", 0) != 0;
}

Config read_config(std::span<char *const> arguments) {
  lucent::config::set_prefix(kPrefix);
  Config config;
  read_arguments(arguments, config);
  if (config.help) {
    return config;
  }
  config.game.hidden = is_hidden_run();
  if (!config.game.hidden) {
    config.log_file = open_log();
  }
  if (lucent::config::present("GAME_FOLDER")) {
    config.game_folders = read_game_folders();
    config.key_file = required_folder("KEY_FOLDER", "prod.keys") / "prod.keys";
  }
  config.big_picture = variable("RECOMPLAUNCHER_MODE") == "bigpicture";
  config.setup_trial = read_setup_trial();
  config.chooser_trial = read_chooser_trial();
  if (config.title.empty()) {
    config.title = lucent::config::text("TITLE");
  }
  if (!config.title.empty() && title_named(config.title) == nullptr) {
    throw BadArgument("the port has no game named " + config.title + "; --help lists them");
  }
  config.save_folder = find_save_folder();
  config.data_folder = config.save_folder.parent_path();
  config.options_file = config.data_folder / "options.cfg";
  config.files_file = config.data_folder / "files.cfg";
  if (const char *folder = SDL_GetBasePath(); folder != nullptr) {
    config.needed_folder = fs::path(reinterpret_cast<const char8_t *>(folder)) / "needed";
  }
  if (const std::string &language = lucent::config::text("LANGUAGE"); !language.empty()) {
    config.game.languages = {language};
  }
  config.game.shader_folder = lucent::config::text("SHADER_FOLDER");
  if (const std::string &use = lucent::config::text("SHADER_USE"); !use.empty()) {
    config.game.shader_use = switchport::nvn::shader_use_named(use);
    if (!config.game.shader_use) {
      throw std::runtime_error("SPARKS_SHADER_USE is objects, objects-sets, pipelines or plain, not " + use);
    }
  }
  config.game.foresees_shaders = lucent::config::text("PREPARE") != "known";
  config.game.sound_folder = lucent::config::text("SOUND_FOLDER");
  for (const auto place : std::views::split(lucent::config::text("WATCH"), ',')) {
    if (!place.empty()) {
      config.game.watches.emplace_back(place.begin(), place.end());
    }
  }
  for (const auto word : std::views::split(lucent::config::text("ARGUMENTS"), ' ')) {
    if (!word.empty()) {
      config.game.arguments.emplace_back(word.begin(), word.end());
    }
  }
  config.control_port = static_cast<std::uint16_t>(lucent::config::number("CONTROL_PORT", 0));
  config.release_server = lucent::config::text("RELEASE_SERVER");
  if (lucent::config::present("WORKERS")) {
    config.workers = static_cast<std::uint32_t>(lucent::config::number("WORKERS", 0));
  }
  return config;
}

} // namespace sparks
