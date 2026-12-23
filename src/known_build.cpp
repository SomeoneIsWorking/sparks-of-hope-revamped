#include "known_build.h"

#include <stdexcept>
#include <string_view>

namespace sparks {

namespace {

inline constexpr std::string_view kKnownBuild = "5b76a43b231e0640521ac66203f7c178";

} // namespace

const switchport::kernel::Module &known_program(const switchport::Game &game) {
  const switchport::kernel::Module &main = game.module("main");
  if (!main.build_id.starts_with(kKnownBuild)) {
    throw std::runtime_error("this is not update 1.6.2225577 of the game");
  }
  return main;
}

} // namespace sparks
