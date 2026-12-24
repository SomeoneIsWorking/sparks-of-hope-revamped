#include "file_judge.h"

#include "sparks_of_hope/known_build.h"
#include "sparks_of_hope/sparks_of_hope.h"

#include "switchport/loader/game_packages.h"
#include "switchport/loader/program_image.h"

#include <lucent/log.h>

#include <algorithm>
#include <exception>
#include <fstream>
#include <optional>
#include <string_view>

namespace sparks {

namespace fs = std::filesystem;
using switchport::loader::PackageSurvey;

namespace {

inline constexpr std::uint64_t kTitle = sparks_of_hope::kTitle.program_id;
inline constexpr std::uint64_t kUpdate = kTitle + 0x800;
inline constexpr std::uint64_t kAddOns = kTitle + 0x1000;
inline constexpr std::uint64_t kAddOnIndex = 0xFFF;
/// Larger than any file of keys.
inline constexpr std::uintmax_t kMostKeyBytes = 1U << 20U;

constexpr std::string_view kOtherGame = "is not Mario + Rabbids Sparks of Hope.";

bool holds_keys(const fs::path &file) {
  if (fs::file_size(file) > kMostKeyBytes) {
    return false;
  }
  std::ifstream input(file, std::ios::binary);
  const std::string text(std::istreambuf_iterator<char>(input), {});
  return text.find("header_key") != std::string::npos || text.find("master_key_") != std::string::npos;
}

bool holds(const PackageSurvey &survey, std::uint64_t title) {
  return std::ranges::find(survey.titles, title) != survey.titles.end();
}

bool holds_add_on(const PackageSurvey &survey) {
  return std::ranges::any_of(survey.titles, [](std::uint64_t title) {
    return (title & ~kAddOnIndex) == kAddOns;
  });
}

/// The role by the tickets, which need no keys; an update's contents carry the game's title too.
std::optional<FileRole> role_by_tickets(const PackageSurvey &survey) {
  if (holds(survey, kTitle)) {
    return FileRole::Game;
  }
  if (holds(survey, kUpdate)) {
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
  if (holds_add_on(survey)) {
    reason = name + " is an add-on. Leave it beside the game's file, where it is found by itself.";
    return FileRole::None;
  }
  if (!survey.titles.empty()) {
    reason = name + " " + std::string(kOtherGame);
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
  if (survey.form == PackageSurvey::Form::Package && holds(opened, kUpdate)) {
    return FileRole::Update;
  }
  if (holds(opened, kTitle)) {
    return FileRole::Game;
  }
  reason = name + " " + std::string(kOtherGame);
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

bool is_add_on(const fs::path &file) {
  try {
    return holds_add_on(switchport::loader::survey_package({}, file));
  } catch (const std::exception &error) {
    lucent::warn("files", "{} is left out: {}", file.string(), error.what());
    return false;
  }
}

std::string judge(const GameFiles &files) {
  constexpr std::string_view kKeys = "These keys do not open the game. Dump prod.keys again from the console, once it "
                                     "starts this update of the game.";
  try {
    const switchport::loader::GamePackages packages(files.keys, std::vector{files.game, files.update});
    if (packages.program_id() != kTitle) {
      return files.game.filename().string() + " " + std::string(kOtherGame);
    }
    const auto program = packages.read_file("main");
    if (!program) {
      return "The game's file is damaged: its program is missing.";
    }
    if (!sparks_of_hope::is_known_build(switchport::loader::unpack_program("main", *program).build_id)) {
      return files.update.filename().string() + " is not update 1.6.2225577, the last one, which is needed.";
    }
    return {};
  } catch (const std::exception &error) {
    lucent::warn("files", "the game does not open: {}", error.what());
    return std::string(kKeys);
  }
}

} // namespace sparks
