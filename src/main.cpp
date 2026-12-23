#include "button_pictures.h"
#include "collector_threads.h"
#include "config.h"
#include "control_channel.h"
#include "data_pages.h"
#include "engine_workers.h"
#include "film_player.h"
#include "frame_limit.h"
#include "game_text.h"
#include "menu_entries.h"
#include "picture_size.h"
#include "player_options.h"
#include "scripted_controller.h"
#include "settings_menu.h"

#include "switchport/host/window.h"
#include "switchport/input/controllers.h"

#include <lucent/log.h>

#include <chrono>
#include <exception>
#include <optional>
#include <stdexcept>
#include <string>

namespace {

constexpr std::string_view kTitle = "Sparks of Hope: Revamped";
/// How often the player's input is read.
constexpr std::chrono::milliseconds kInputPeriod{4};

/// Gives the options to those who follow them while the game runs.
void apply(const sparks::PlayerOptions &options, sparks::FrameLimit &limit, switchport::host::Window *window) {
  limit.set(static_cast<float>(options.frame_rate.get()));
  if (window != nullptr) {
    window->set_fullscreen(options.full_screen.get());
  }
}

/// Whether the pictures are Xbox ones, by the player's choice or else the controller in use.
bool shows_xbox(const sparks::PlayerOptions &options, const switchport::input::Controllers *controllers) {
  switch (static_cast<sparks::ButtonStyle>(options.button_style.get())) {
  case sparks::ButtonStyle::Xbox:
    return true;
  case sparks::ButtonStyle::Switch:
    return false;
  default:
    return controllers == nullptr || !controllers->has_console_letters();
  }
}

int run(const sparks::Config &config) {
  sparks::PlayerOptions options(config.options_file);
  std::optional<switchport::host::Window> window;
  if (!config.game.hidden || switchport::host::Window::available()) {
    window.emplace(switchport::host::WindowOptions{
        .title = std::string(kTitle), .fullscreen = options.full_screen.get(), .hidden = config.game.hidden});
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
  sparks::set_picture_size(game, options.picture_lines.get());
  sparks::repair_film_player(game);
  sparks::repair_collector_threads(game);
  sparks::SettingsMenu menu(game, sparks::menu_entries(options));
  const sparks::DataPages pages(game, menu.list_rules());
  const sparks::GameText words(game, menu.texts());
  sparks::FrameLimit limit(game);
  apply(options, limit, nullptr);
  sparks::ButtonPictures buttons(game);
  const sparks::ControlChannel control(config.control_port, game, controller, limit);
  lucent::info("sparks", "Sparks of Hope {}", game.version());
  game.start();
  while (!game.process().wait(kInputPeriod)) {
    if (window && !window->update()) {
      break;
    }
    if (options.update()) {
      apply(options, limit, window ? &*window : nullptr);
    } else if (window) {
      options.full_screen.set(window->fullscreen());
    }
    if (player) {
      player->set_bottom_is_a(options.bottom_confirms.get());
      player->update();
    }
    buttons.show(shows_xbox(options, player ? &*player : nullptr), options.bottom_confirms.get());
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
