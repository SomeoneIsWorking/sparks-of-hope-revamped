#include "add_on_cards.h"

#include "build.h"

#include <main_symbols.hpp>

#include <array>

namespace sparks::sparks_of_hope {

namespace {

inline constexpr std::uint32_t kNoCards = 0x2A1F03E8; // mov w8, wzr

} // namespace

void skip_add_on_cards(switchport::Game &game) {
  const std::uint64_t base = known_program(game, kBuild).base;
  game.process().write_code(base + symbols::main::new_content_banners_count, std::array{kNoCards});
}

} // namespace sparks::sparks_of_hope
