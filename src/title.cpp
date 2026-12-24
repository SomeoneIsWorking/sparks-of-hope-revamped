#include "title.h"

#include "kingdom_battle/kingdom_battle.h"
#include "sparks_of_hope/sparks_of_hope.h"

#include "switchport/loader/game_packages.h"

#include <algorithm>
#include <array>
#include <format>
#include <stdexcept>

namespace sparks {

namespace {

constexpr std::array kTitles{&sparks_of_hope::kTitle, &kingdom_battle::kTitle};

} // namespace

const Title &title_of(const switchport::GameOptions &game) {
  const std::uint64_t id = switchport::loader::GamePackages(game.key_file, game.packages).program_id();
  const auto *const title = std::ranges::find(kTitles, id, &Title::program_id);
  if (title == kTitles.end()) {
    throw std::runtime_error(std::format("the port does not play the game {:016x}", id));
  }
  return **title;
}

} // namespace sparks
