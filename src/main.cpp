#include "collector_threads.h"
#include "config.h"
#include "control_channel.h"
#include "engine_workers.h"
#include "film_player.h"
#include "frame_limit.h"
#include "scripted_controller.h"

#include "switchport/host/window.h"
#include "switchport/input/controllers.h"

#include <lucent/log.h>

#include <chrono>
#include <exception>
#include <optional>
#include <stdexcept>

namespace {

constexpr std::string_view kTitle = "Sparks of Hope: Revamped";
/// How often the player's input is read.
constexpr std::chrono::milliseconds kInputPeriod{4};

int run(const sparks::Config &config) {
  std::optional<switchport::host::Window> window;
  if (!config.game.hidden || switchport::host::Window::available()) {
    window.emplace(switchport::host::WindowOptions{
        .title = std::string(kTitle), .fullscreen = config.fullscreen, .hidden = config.game.hidden});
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
  sparks::set_engine_workers(game, config.game.cores);
  sparks::repair_film_player(game);
  sparks::repair_collector_threads(game);
  sparks::FrameLimit limit(game);
  limit.set(config.frame_limit);
  const sparks::ControlChannel control(config.control_port, game, controller, limit);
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
  if (game.process().faulted()) {
    throw std::runtime_error("The game stopped because of an error. The log has the details.");
  }
  return 0;
}

} // namespace

int main() {
  try {
    return run(sparks::read_config());
  } catch (const std::exception &error) {
    lucent::error("sparks", "{}", error.what());
    if (!sparks::is_hidden_run()) {
      switchport::host::show_error(kTitle, error.what());
    }
    return 1;
  }
}
