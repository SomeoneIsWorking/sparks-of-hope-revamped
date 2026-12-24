#include "known_build.h"

#include <stdexcept>
#include <string_view>

namespace sparks::sparks_of_hope {

namespace {

inline constexpr std::string_view kKnownBuild = "5b76a43b231e0640521ac66203f7c178";

} // namespace

bool is_known_build(std::string_view build_id) {
  return build_id.starts_with(kKnownBuild);
}

const switchport::kernel::Module &known_program(const switchport::Game &game) {
  const switchport::kernel::Module &main = game.module("main");
  if (!is_known_build(main.build_id)) {
    throw std::runtime_error("this is not update 1.6.2225577 of the game");
  }
  return main;
}

} // namespace sparks::sparks_of_hope
