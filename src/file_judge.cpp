#include "file_judge.h"

#include "title.h"

#include "switchport/loader/game_packages.h"
#include "switchport/loader/program_image.h"

#include <lucent/log.h>

#include <algorithm>
#include <exception>
#include <format>
#include <fstream>
#include <optional>
#include <string_view>

namespace sparks {

namespace fs = std::filesystem;
using switchport::loader::PackageSurvey;

namespace {

/// An update's identifier is its game's and this, an add-on's its game's, the second number and its own, up to the
/// third.
inline constexpr std::uint64_t kUpdate = 0x800;
inline constexpr std::uint64_t kAddOns = 0x1000;
inline constexpr std::uint64_t kMostAddOns = 0xFFF;
/// Larger than any file of keys.
inline constexpr std::uintmax_t kMostKeyBytes = 1U << 20U;

/// "x.nsp is neither Mario + Rabbids Sparks of Hope nor ..."
std::string other_game(const std::string &file) {
  std::string text = file + " is neither";
  for (const Title *title : titles()) {
    text += std::format("{} Mario + Rabbids {}", title == titles().front() ? "" : " nor", title->name);
  }
  return text + ".";
}

bool holds_keys(const fs::path &file) {
  if (fs::file_size(file) > kMostKeyBytes) {
    return false;
  }
  std::ifstream input(file, std::ios::binary);
  const std::string text(std::istreambuf_iterator<char>(input), {});
  return text.find("header_key") != std::string::npos || text.find("master_key_") != std::string::npos;
}

bool holds_game(const PackageSurvey &survey) {
  return std::ranges::any_of(survey.titles, find_title);
}

bool holds_update(const PackageSurvey &survey) {
  return std::ranges::any_of(survey.titles, [](std::uint64_t id) {
    return find_title(id - kUpdate) != nullptr;
  });
}

const Title *title_with_add_on(const PackageSurvey &survey) {
  for (const std::uint64_t id : survey.titles) {
    if (const Title *title = find_title((id & ~kMostAddOns) - kAddOns)) {
      return title;
    }
  }
  return nullptr;
}

/// The role by the tickets, which need no keys; an update's contents carry the game's title too.
std::optional<FileRole> role_by_tickets(const PackageSurvey &survey) {
  if (holds_game(survey)) {
    return FileRole::Game;
  }
  if (holds_update(survey)) {
    return survey.form == PackageSurvey::Form::Card ? FileRole::Game : FileRole::Update;
  }
  return std::nullopt;
}

FileRole
recognise_package(const PackageSurvey &survey, const fs::path &file, const fs::path &keys, std::string &reason) {
  const std::string name = file.filename().string();
  if (const auto role = role_by_tickets(survey)) {
    return *role;
  }
  if (title_with_add_on(survey) != nullptr) {
    reason = name + " is an add-on. Leave it beside the game's file, where it is found by itself.";
    return FileRole::None;
  }
  if (!survey.titles.empty()) {
    reason = other_game(name);
    return FileRole::None;
  }
  if (keys.empty()) {
    if (survey.form == PackageSurvey::Form::Card) {
      return FileRole::Game;
    }
    reason = "Choose prod.keys first, then " + name + ".";
    return FileRole::None;
  }
  const PackageSurvey opened = switchport::loader::survey_package(keys, file);
  if (survey.form == PackageSurvey::Form::Package && holds_update(opened)) {
    return FileRole::Update;
  }
  if (holds_game(opened)) {
    return FileRole::Game;
  }
  reason = other_game(name);
  return FileRole::None;
}

} // namespace

FileRole recognise(const fs::path &file, const fs::path &keys, std::string &reason) {
  const std::string name = file.filename().string();
  try {
    const PackageSurvey survey = switchport::loader::survey_package({}, file);
    if (survey.form != PackageSurvey::Form::None) {
      return recognise_package(survey, file, keys, reason);
    }
    if (holds_keys(file)) {
      return FileRole::Keys;
    }
    reason = name + " is neither the game (XCI or NSP), its update (NSP) nor prod.keys.";
  } catch (const std::exception &error) {
    lucent::warn("files", "{}: {}", file.string(), error.what());
    reason = name + " is damaged or cannot be read.";
  }
  return FileRole::None;
}

std::vector<fs::path> add_ons_beside(const fs::path &folder, const GameFiles &files) {
  const PackageSurvey game = switchport::loader::survey_package(files.keys, files.game);
  std::vector<fs::path> found;
  std::error_code unreadable;
  for (const auto &entry : fs::directory_iterator(folder, unreadable)) {
    if (!is_package_named(entry.path(), ".nsp") || !entry.is_regular_file(unreadable)) {
      continue;
    }
    try {
      const Title *title = title_with_add_on(switchport::loader::survey_package({}, entry.path()));
      if (title != nullptr && std::ranges::find(game.titles, title->program_id) != game.titles.end()) {
        found.push_back(entry.path());
      }
    } catch (const std::exception &error) {
      lucent::warn("files", "{} is left out: {}", entry.path().string(), error.what());
    }
  }
  std::ranges::sort(found);
  return found;
}

std::string judge(const GameFiles &files) {
  constexpr std::string_view kKeys = "These keys do not open the game. Dump prod.keys again from the console, once it "
                                     "starts this update of the game.";
  try {
    const switchport::loader::GamePackages packages(files.keys, std::vector{files.game, files.update});
    const Title *title = find_title(packages.program_id());
    if (title == nullptr) {
      return other_game(files.game.filename().string());
    }
    const auto program = packages.read_file("main");
    if (!program) {
      return "The game's file is damaged: its program is missing.";
    }
    if (!title->build.matches(switchport::loader::unpack_program("main", *program).build_id)) {
      return std::format("{} is not update {} of {}, the last one, which is needed.",
                         files.update.filename().string(),
                         title->build.update,
                         title->name);
    }
    return {};
  } catch (const std::exception &error) {
    lucent::warn("files", "the game does not open: {}", error.what());
    return std::string(kKeys);
  }
}

} // namespace sparks
