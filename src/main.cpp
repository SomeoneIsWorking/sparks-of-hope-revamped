#include "config.h"
#include "control_channel.h"
#include "game_files.h"
#include "help.h"
#include "player_options.h"
#include "scripted_controller.h"
#include "setup_screen.h"
#include "title.h"
#include "updates.h"

#include "switchport/host/window.h"
#include "switchport/input/controllers.h"
#include "switchport/input/virtual_pad.h"

#include <lucent/log.h>

#include <chrono>
#include <exception>
#include <memory>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

namespace {

constexpr std::string_view kProduct = "Sparks of Hope: Revamped";
constexpr std::string_view kHelp = "Plays Mario + Rabbids Sparks of Hope or Kingdom Battle from your own files.\n\n"
                                   "  --game=<file>    the game, XCI or NSP\n"
                                   "  --update=<file>  its last update, NSP\n"
                                   "  --keys=<file>    prod.keys of your Switch\n"
                                   "  --choose-files   ask for the three again\n\n"
                                   "Without the three a window asks for them the first time.\n";
/// After this many pictures the game runs, so this version works.
constexpr std::uint64_t kWorkingPictures = 50;
/// How often the player's input is read.
constexpr std::chrono::milliseconds kInputPeriod{4};

/// Gives the options to those who follow them while the game runs.
void apply(const sparks::PlayerOptions &options, sparks::TitlePart &part, switchport::host::Window *window) {
  part.limit_frames(static_cast<float>(options.frame_rate.get()));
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
  const sparks::Title &title = sparks::title_of(config.game);
  config.use(title);
  std::optional<switchport::host::Window> window;
  if (!config.game.hidden || switchport::host::Window::available()) {
    window.emplace(switchport::host::WindowOptions{.title = std::string(title.window_title),
                                                   .fullscreen = options.full_screen.get(),
                                                   .hidden = config.game.hidden});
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
  std::optional<sparks::Updates> updates;
  if (!self_update::started_by_launcher()) {
    updates.emplace(config.data_folder, config.release_server);
    if (options.look_for_updates.get()) {
      updates->look_quietly();
    }
  }
  const std::unique_ptr<sparks::TitlePart> part = title.make_part(
      {.game = game, .options = options, .updates = updates ? &*updates : nullptr, .workers = config.game.cores});
  apply(options, *part, nullptr);
  const sparks::ControlChannel control(config.control_port, game, controller, *part, pad ? &*pad : nullptr);
  lucent::info("sparks", "{} {} in the port {}", title.name, game.version(), sparks::port_version());
  game.start();
  while (!game.process().wait(kInputPeriod)) {
    if ((window && !window->update()) || (updates && updates->wants_restart())) {
      break;
    }
    if (game.graphics().presented() >= kWorkingPictures) {
      self_update::confirm_started();
    }
    if (options.update()) {
      apply(options, *part, window ? &*window : nullptr);
    } else if (window) {
      options.full_screen.set(window->fullscreen());
    }
    if (player) {
      player->set_bottom_is_a(options.bottom_confirms.get());
      player->update();
    }
    part->show_buttons(shows_xbox(options, player ? &*player : nullptr), options.bottom_confirms.get());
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
      switchport::host::show_error(kProduct, error.what());
    }
    return 1;
  }
}
