#pragma once

#include "frame_limit.h"
#include "scripted_controller.h"

#include "switchport/game/game.h"

#include <lucent/http.h>

namespace sparks {

/// The loopback port tools drive a run through: state, input, stop.
class ControlChannel {
public:
  ControlChannel(std::uint16_t port, switchport::Game &game, ScriptedController &controller, FrameLimit &limit);

private:
  lucent::http::Response answer(const lucent::http::Request &request);

  switchport::Game &game_;
  ScriptedController &controller_;
  FrameLimit &limit_;
  lucent::http::Server server_;
};

} // namespace sparks
