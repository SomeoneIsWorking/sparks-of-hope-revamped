#pragma once

#include "switchport/game/game.h"

namespace sparks {

inline constexpr std::uint32_t kConsoleWorkers = 3;
/// The engine's queues have room for one more worker than the console's.
inline constexpr std::uint32_t kMostWorkers = 4;

/// Gives the engine `count` threads for the work of a picture, each with a core of its own; before the game starts.
/// See docs/engine-workers.md. Throws `std::runtime_error` when the program is not the version whose addresses are
/// known.
void set_engine_workers(switchport::Game &game, std::uint32_t count);

} // namespace sparks
