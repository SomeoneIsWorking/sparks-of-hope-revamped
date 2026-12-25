#include "game_choice.h"

#include "snowdrop/title_art.h"

#include "switchport/loader/game_packages.h"

#include <lucent/log.h>

#include <algorithm>
#include <exception>
#include <format>
#include <future>
#include <stdexcept>
#include <utility>
#include <vector>

namespace sparks {

namespace {

chooser::Shown show(const OwnedGame &game) {
  const Title &title = *game.title;
  chooser::Shown shown{
      .name = title.name, .art = std::nullopt, .focus_x = title.art.focus_x, .focus_y = title.art.focus_y};
  try {
    shown.art = snowdrop::load_art(title.art, switchport::loader::GamePackages(game.key_file, game.packages));
  } catch (const std::exception &error) {
    lucent::warn("picker", "{} has no picture: {}", title.name, error.what());
  }
  return shown;
}

} // namespace

const OwnedGame *GameChoice::make() {
  const bool resumes = options_.resume.get();
  options_.resume.set(false);
  const OwnedGame *game = nullptr;
  if (!config_.title.empty()) {
    game = &named();
  } else if (games_.size() == 1) {
    game = games_.data();
  } else if (resumes) {
    game = &games_[played_last()];
  } else {
    game = pick();
  }
  if (game != nullptr) {
    options_.last_title.set(place_of(*game->title));
  }
  return game;
}

const OwnedGame &GameChoice::named() const {
  const auto game = std::ranges::find(games_, title_named(config_.title), &OwnedGame::title);
  if (game == games_.end()) {
    throw std::runtime_error(
        std::format("There are no files of {} yet. Start the port with --choose-files to add them.",
                    title_named(config_.title)->name));
  }
  return *game;
}

std::size_t GameChoice::played_last() const {
  const auto last = std::ranges::find(games_, options_.last_title.get(), [](const OwnedGame &game) {
    return place_of(*game.title);
  });
  return last == games_.end() ? 0 : static_cast<std::size_t>(last - games_.begin());
}

const OwnedGame *GameChoice::pick() {
  if (config_.game.hidden && !config_.chooser_trial) {
    throw std::runtime_error("a hidden run with both games names one with SPARKS_TITLE");
  }
  std::vector<std::future<chooser::Shown>> loading;
  loading.reserve(games_.size());
  for (const OwnedGame &game : games_) {
    loading.push_back(std::async(std::launch::async, show, std::cref(game)));
  }
  std::vector<chooser::Shown> shown;
  shown.reserve(loading.size());
  for (std::future<chooser::Shown> &game : loading) {
    shown.push_back(game.get());
  }
  chooser_.emplace(std::move(shown), played_last(), options_, kProduct, config_.chooser_trial);
  const std::optional<std::size_t> picked = chooser_->run();
  return picked ? &games_[*picked] : nullptr;
}

} // namespace sparks
