#include "game_library.h"

#include "game_files.h"
#include "setup_screen.h"

#include <lucent/log.h>

#include <algorithm>
#include <optional>
#include <set>
#include <stdexcept>
#include <string_view>
#include <utility>

namespace sparks {

namespace fs = std::filesystem;

namespace {

OwnedGame owned(const GameFiles &files) {
  std::vector<fs::path> packages = packages_of(files);
  const Title &title = title_of(files.keys, packages);
  return {.title = &title, .key_file = files.keys, .packages = std::move(packages)};
}

/// Puts a game in the place of the same title's.
void add(std::vector<OwnedGame> &games, OwnedGame game) {
  std::erase_if(games, [&game](const OwnedGame &other) {
    return other.title == game.title;
  });
  games.push_back(std::move(game));
}

/// Asks for one game's files, and keeps them beside those of the other game.
std::optional<ChosenGame> ask_for_game(const Config &config, std::vector<KeptGame> kept, FilesQuestion question) {
  question.kept = kept;
  const std::optional<ChosenFiles> answer = ask_for_game_files(question, config.setup_trial);
  if (!answer) {
    return std::nullopt;
  }
  GameFiles files = answer->files;
  OwnedGame game = owned(files);
  for (KeptGame &other : kept) {
    if (other.title.empty() && other.files.present()) {
      other.title = title_of(other.files.keys, std::vector{other.files.game, other.files.update}).word;
    }
  }
  for (const KeptGame &other : kept) {
    if (other.title == game.title->word) {
      const std::vector<fs::path> &before = other.files.add_ons;
      files.add_ons.insert(files.add_ons.begin(), before.begin(), before.end());
    }
  }
  const std::set<fs::path> each(files.add_ons.begin(), files.add_ons.end());
  files.add_ons.assign(each.begin(), each.end());
  game.packages = packages_of(files);
  std::erase_if(kept, [&game](const KeptGame &other) {
    return other.title.empty() || other.title == game.title->word;
  });
  kept.push_back({.title = std::string(game.title->word), .files = files});
  keep_games(kept, config.files_file);
  return ChosenGame{.game = std::move(game), .now = answer->now};
}

std::vector<OwnedGame> find_kept(const Config &config, PlayerOptions &options) {
  const std::vector<KeptGame> kept = read_kept_games(config.files_file);
  lucent::info("files", "{} games were chosen before, by {}", kept.size(), config.files_file.string());
  std::vector<OwnedGame> games;
  std::vector<fs::path> gone;
  for (const KeptGame &game : kept) {
    const std::vector<fs::path> missing = game.files.missing();
    for (const fs::path &file : missing) {
      gone.push_back(file);
      lucent::warn("files", "a file chosen before is not there: {}", file.string());
    }
    if (missing.empty()) {
      add(games, owned(game.files));
    }
  }
  const bool has_wanted = config.title.empty()
                              ? !games.empty()
                              : std::ranges::find(games, title_named(config.title), &OwnedGame::title) != games.end();
  // The port started itself again: the question was answered before.
  const bool asked = config.choose_files && !options.resume.get();
  if (!config.setup_trial && !asked && has_wanted) {
    return games;
  }
  if (config.game.hidden && !config.setup_trial) {
    throw std::runtime_error("set SPARKS_GAME_FOLDER and SPARKS_KEY_FOLDER");
  }
  std::optional<ChosenGame> chosen = ask_for_game(config,
                                                  kept,
                                                  {.kept = {},
                                                   .missing = gone,
                                                   .wanted = config.title.empty() ? nullptr : title_named(config.title),
                                                   .game_runs = {}});
  if (!chosen) {
    return {};
  }
  options.last_title.set(place_of(*chosen->game.title));
  add(games, std::move(chosen->game));
  return games;
}

} // namespace

std::vector<OwnedGame> find_games(const Config &config, PlayerOptions &options) {
  std::vector<OwnedGame> games;
  if (config.named_files.present()) {
    games.push_back(owned(config.named_files));
  } else if (!config.game_folders.empty()) {
    for (const fs::path &folder : config.game_folders) {
      std::vector<fs::path> packages = packages_in(folder);
      const Title &title = title_of(config.key_file, packages);
      add(games, {.title = &title, .key_file = config.key_file, .packages = std::move(packages)});
    }
  } else {
    games = find_kept(config, options);
  }
  std::ranges::sort(games, {}, [](const OwnedGame &game) {
    return place_of(*game.title);
  });
  return games;
}

std::optional<ChosenGame> add_game(const Config &config, const std::function<bool()> &game_runs) {
  return ask_for_game(config,
                      read_kept_games(config.files_file),
                      {.kept = {}, .missing = {}, .wanted = nullptr, .game_runs = game_runs});
}

} // namespace sparks
