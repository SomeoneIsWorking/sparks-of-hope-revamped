#pragma once

#include "frame_limit.h"
#include "scripted_controller.h"

#include "switchport/game/game.h"
#include "switchport/input/virtual_pad.h"

#include <lucent/http.h>

namespace sparks {

/// The loopback port tools drive a run through: state, input, stop.
class ControlChannel {
public:
  /// `pad` may be null. All but the port outlive this.
  ControlChannel(std::uint16_t port,
                 switchport::Game &game,
                 ScriptedController &controller,
                 FrameLimit &limit,
                 switchport::input::VirtualPad *pad);

private:
  lucent::http::Response answer(const lucent::http::Request &request);
  [[nodiscard]] lucent::http::Response move_pad(std::string_view query) const;

  switchport::Game &game_;
  ScriptedController &controller_;
  FrameLimit &limit_;
  switchport::input::VirtualPad *pad_;
  lucent::http::Server server_;
};

} // namespace sparks
