#pragma once

#include "scripted_controller.h"
#include "title.h"
#include "updates.h"

#include "switchport/game/game.h"
#include "switchport/input/virtual_pad.h"

#include <lucent/http.h>

namespace sparks {

/// The loopback port tools drive a run through: state, input, stop.
class ControlChannel {
public:
  /// `pad` and `updates` may be null. All but the port outlive this.
  ControlChannel(std::uint16_t port,
                 switchport::Game &game,
                 ScriptedController &controller,
                 TitlePart &title,
                 switchport::input::VirtualPad *pad,
                 Updates *updates);

private:
  lucent::http::Response answer(const lucent::http::Request &request);
  [[nodiscard]] lucent::http::Response move_pad(std::string_view query) const;
  [[nodiscard]] lucent::http::Response update(std::string_view query) const;

  switchport::Game &game_;
  ScriptedController &controller_;
  TitlePart &title_;
  switchport::input::VirtualPad *pad_;
  Updates *updates_;
  lucent::http::Server server_;
};

} // namespace sparks
