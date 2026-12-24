#include "known_build.h"

#include <format>
#include <stdexcept>

namespace sparks {

const switchport::kernel::Module &known_program(const switchport::Game &game, const KnownBuild &build) {
  const switchport::kernel::Module &main = game.module("main");
  if (!build.matches(main.build_id)) {
    throw std::runtime_error(std::format("this is not update {} of the game", build.update));
  }
  return main;
}

} // namespace sparks
