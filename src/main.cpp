#include "config.h"
#include "control_channel.h"
#include "scripted_controller.h"

#include "switchport/host/window.h"
#include "switchport/input/controllers.h"

#include <lucent/log.h>

#include <chrono>
#include <exception>
#include <optional>

namespace {

/// How often the player's input is read.
constexpr std::chrono::milliseconds kInputPeriod{4};

int run() {
  const sparks::Config config = sparks::read_config();
  std::optional<switchport::host::Window> window;
  if (!config.game.hidden || switchport::host::Window::available()) {
    window.emplace(switchport::host::WindowOptions{
        .title = "Sparks of Hope: Revamped", .fullscreen = config.fullscreen, .hidden = config.game.hidden});
  } else {
    lucent::info("window", "no display, so pictures only reach the control channel");
  }
  // A hidden run takes its input from the control channel alone.
  std::optional<switchport::input::Controllers> player;
  if (!config.game.hidden) {
    player.emplace();
  }
  sparks::ScriptedController controller(player ? &*player : nullptr);
  switchport::Game game(config.game, controller, window ? &*window : nullptr);
  const sparks::ControlChannel control(config.control_port, game, controller);
  lucent::info("sparks", "Sparks of Hope {}", game.version());
  game.start();
  while (!game.process().wait(kInputPeriod)) {
    if (window && !window->update()) {
      break;
    }
    if (player) {
      player->update();
    }
  }
  return 0;
}

} // namespace

int main() {
  try {
    return run();
  } catch (const std::exception &error) {
    lucent::error("sparks", "{}", error.what());
    return 1;
  }
}
