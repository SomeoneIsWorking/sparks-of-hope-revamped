#pragma once

#include "files_request.h"
#include "player_input.h"
#include "player_options.h"
#include "title.h"
#include "updates.h"

#include "switchport/game/game.h"
#include "switchport/host/window.h"

#include <lucent/http.h>

#include <list>
#include <string>
#include <string_view>

namespace sparks {

/// The loopback port tools drive a run through: state, the game's own commands, stop.
class ControlChannel {
public:
  /// `updates` and `window` may be null. All but the port outlive this.
  ControlChannel(std::uint16_t port,
                 switchport::Game &game,
                 PlayerInput &input,
                 FilesRequest &files,
                 TitlePart &title,
                 PlayerOptions &options,
                 Updates *updates,
                 switchport::host::Window *window);

private:
  /// Gives a file to the window that asks for game files, as if it was dropped there.
  void drop(std::string_view file);
  lucent::http::Response answer(const lucent::http::Request &request);
  [[nodiscard]] lucent::http::Response resize_window(std::string_view query) const;
  [[nodiscard]] lucent::http::Response update(std::string_view query) const;

  switchport::Game &game_;
  PlayerInput &input_;
  FilesRequest &files_;
  TitlePart &title_;
  PlayerOptions &options_;
  Updates *updates_;
  switchport::host::Window *window_;
  /// SDL's events for dropped files only point to their names.
  std::list<std::string> dropped_;
  lucent::http::Server server_;
};

} // namespace sparks
