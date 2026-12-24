#include "battle_groups.h"
#include "button_pictures.h"
#include "collector_threads.h"
#include "config.h"
#include "control_channel.h"
#include "data_pages.h"
#include "engine_workers.h"
#include "film_player.h"
#include "frame_limit.h"
#include "game_files.h"
#include "game_text.h"
#include "help.h"
#include "menu_entries.h"
#include "picture_size.h"
#include "player_options.h"
#include "scripted_controller.h"
#include "settings_menu.h"
#include "setup_screen.h"
#include "updates.h"

#include "switchport/host/window.h"
#include "switchport/input/controllers.h"
#include "switchport/input/virtual_pad.h"

#include <lucent/log.h>

#include <chrono>
#include <exception>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

namespace {

constexpr std::string_view kTitle = "Sparks of Hope: Revamped";
constexpr std::string_view kHelp = "Plays Mario + Rabbids Sparks of Hope from your own files.\n\n"
                                   "  --game=<file>    the game, XCI or NSP\n"
                                   "  --update=<file>  its update 1.6.2225577, NSP\n"
                                   "  --keys=<file>    prod.keys of your Switch\n"
                                   "  --choose-files   ask for the three again\n\n"
                                   "Without the three a window asks for them the first time.\n";
/// After this many pictures the game runs, so this version works.
constexpr std::uint64_t kWorkingPictures = 50;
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

/// Fills in the game's files: those the command line names, else the choice kept from before, else what the player
/// chooses now. False when the player chose nothing.
bool find_game(sparks::Config &config, sparks::PlayerOptions &options) {
  sparks::GameFiles files = config.named_files;
  if (!files.present()) {
    files = sparks::read_game_files(config.files_file);
  }
  if (config.setup_trial || config.choose_files || options.choose_files.get() || !files.present()) {
    if (config.game.hidden && !config.setup_trial) {
      throw std::runtime_error("set SPARKS_GAME_FOLDER and SPARKS_KEY_FOLDER");
    }
    const auto chosen = sparks::ask_for_game_files(config.setup_trial);
    if (!chosen) {
      return false;
    }
    files = *chosen;
    sparks::keep_game_files(files, config.files_file);
    options.choose_files.set(false);
  }
  config.game.key_file = files.keys;
  config.game.packages = sparks::packages_of(files);
  return true;
}

int run(sparks::Config config) {
  sparks::PlayerOptions options(config.options_file);
  if (config.big_picture) {
    options.full_screen.set_for_this_run(true);
  }
  if (config.game.packages.empty() && !find_game(config, options)) {
    return 0;
  }
  std::optional<switchport::host::Window> window;
  if (!config.game.hidden || switchport::host::Window::available()) {
    window.emplace(switchport::host::WindowOptions{
        .title = std::string(kTitle), .fullscreen = options.full_screen.get(), .hidden = config.game.hidden});
  } else {
    lucent::info("window", "no display, so pictures only reach the control channel");
  }
  std::optional<switchport::input::VirtualPad> pad;
  if (config.virtual_pad) {
    pad.emplace();
  }
  // Any other hidden run takes its input from the control channel alone.
  std::optional<switchport::input::Controllers> player;
  if (!config.game.hidden || pad) {
    player.emplace();
  }
  sparks::ScriptedController controller(player ? &*player : nullptr);
  switchport::Game game(config.game, controller, window ? &*window : nullptr);
  sparks::set_engine_workers(game, config.game.cores);
  sparks::set_picture_size(game, options.picture_lines.get());
  sparks::repair_film_player(game);
  sparks::repair_battle_groups(game);
  sparks::repair_collector_threads(game);
  std::optional<sparks::Updates> updates;
  if (!self_update::started_by_launcher()) {
    updates.emplace(config.data_folder, config.release_server);
    if (options.look_for_updates.get()) {
      updates->look_quietly();
    }
  }
  sparks::SettingsMenu menu(game, sparks::menu_entries(options, updates ? &*updates : nullptr));
  const sparks::DataPages pages(game, menu.list_rules());
  const sparks::GameText words(game, menu.texts());
  sparks::FrameLimit limit(game);
  apply(options, limit, nullptr);
  sparks::ButtonPictures buttons(game);
  const sparks::ControlChannel control(config.control_port, game, controller, limit, pad ? &*pad : nullptr);
  lucent::info("sparks", "Sparks of Hope {} in the port {}", game.version(), sparks::port_version());
  game.start();
  while (!game.process().wait(kInputPeriod)) {
    if ((window && !window->update()) || (updates && updates->wants_restart())) {
      break;
    }
    if (game.graphics().presented() >= kWorkingPictures) {
      self_update::confirm_started();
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

int main(int count, char **arguments) {
  try {
    if (const std::optional<int> ended = sparks::begin_updates(count, arguments)) {
      return *ended;
    }
    sparks::Config config = sparks::read_config(std::span(arguments, static_cast<std::size_t>(count)).subspan(1));
    if (config.help) {
      sparks::print_help(kHelp);
      return 0;
    }
    return self_update::finish(run(std::move(config)));
  } catch (const std::exception &error) {
    lucent::error("sparks", "{}", error.what());
    if (!sparks::is_hidden_run()) {
      switchport::host::show_error(kTitle, error.what());
    }
    return 1;
  }
}
