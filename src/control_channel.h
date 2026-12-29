#pragma once

#include "player_input.h"
#include "player_options.h"
#include "title.h"
#include "updates.h"

#include "switchport/game/game.h"
#include "switchport/host/window.h"

#include <lucent/http.h>

namespace sparks {

/// The loopback port tools drive a run through: state, the game's own commands, stop.
class ControlChannel {
public:
  /// `updates` and `window` may be null. All but the port outlive this.
  ControlChannel(std::uint16_t port,
                 switchport::Game &game,
                 PlayerInput &input,
                 TitlePart &title,
                 PlayerOptions &options,
                 Updates *updates,
                 switchport::host::Window *window);

private:
  lucent::http::Response answer(const lucent::http::Request &request);
  [[nodiscard]] lucent::http::Response resize_window(std::string_view query) const;
  [[nodiscard]] lucent::http::Response update(std::string_view query) const;

  switchport::Game &game_;
  PlayerInput &input_;
  TitlePart &title_;
  PlayerOptions &options_;
  Updates *updates_;
  switchport::host::Window *window_;
  lucent::http::Server server_;
};

} // namespace sparks
