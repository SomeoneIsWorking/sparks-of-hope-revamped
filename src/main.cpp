#include "config.h"
#include "control_channel.h"
#include "game_choice.h"
#include "game_library.h"
#include "help.h"
#include "player_options.h"
#include "scripted_controller.h"
#include "title.h"
#include "updates.h"

#include "switchport/host/window.h"
#include "switchport/input/controllers.h"
#include "switchport/input/virtual_pad.h"

#include <lucent/log.h>

#include <chrono>
#include <exception>
#include <filesystem>
#include <memory>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

constexpr std::string_view kHelp = "Plays Mario + Rabbids Sparks of Hope or Kingdom Battle from your own files.\n\n"
                                   "  --game=<file>    the game, XCI or NSP\n"
                                   "  --update=<file>  its last update, NSP\n"
                                   "  --keys=<file>    prod.keys of your Switch\n"
                                   "  --title=<name>   sparks-of-hope or kingdom-battle, without asking which\n"
                                   "  --choose-files   ask for a game's files again, or for the other game's\n\n"
                                   "Without the three files a window asks for them the first time. With both games\n"
                                   "you choose one at each start.\n";
/// After this many pictures the game runs, so this version works.
constexpr std::uint64_t kWorkingPictures = 50;
/// How often the player's input is read.
constexpr std::chrono::milliseconds kInputPeriod{4};

/// The graphics card went away under the game with this history folder.
class LostCard : public std::runtime_error {
public:
  explicit LostCard(std::filesystem::path history_folder)
      : std::runtime_error("The graphics card stopped answering, so the game had to end.\n\nPlease report it with "
                           "the log, which says what the card was doing. A newer graphics driver may help."),
        history_folder_(std::move(history_folder)) {}
  [[nodiscard]] const std::filesystem::path &history_folder() const {
    return history_folder_;
  }

private:
  std::filesystem::path history_folder_;
};

/// Gives the options to those who follow them while the game runs.
void apply(const sparks::PlayerOptions &options, sparks::TitlePart &part, switchport::host::Window *window) {
  part.limit_frames(static_cast<float>(options.frame_rate.get()));
  if (window != nullptr) {
    window->set_fullscreen(options.full_screen.get());
  }
}

int run(sparks::Config config) {
  sparks::PlayerOptions options(config.options_file);
  if (config.big_picture) {
    options.full_screen.set_for_this_run(true);
  }
  const std::vector<sparks::OwnedGame> games = sparks::find_games(config, options);
  if (games.empty()) {
    return 0;
  }
  sparks::GameChoice choice(config, options, games);
  const sparks::OwnedGame *chosen = choice.make();
  if (chosen == nullptr) {
    return 0;
  }
  const sparks::Title &title = *chosen->title;
  config.use(*chosen);
  std::optional<switchport::host::Window> window;
  if (!config.game.hidden || switchport::host::Window::available()) {
    window.emplace(switchport::host::WindowOptions{.title = std::string(title.window_title),
                                                   .fullscreen = options.full_screen.get(),
                                                   .hidden = config.game.hidden});
  } else {
    lucent::info("window", "no display, so pictures only reach the control channel");
  }
  choice.close_window();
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
  const switchport::kernel::RunningProgram running = game.run();
  while (!game.process().wait(kInputPeriod)) {
    if (window && !window->update()) {
      break;
    }
    if (updates && updates->wants_restart()) {
      options.resume.set(true);
      static_cast<void>(options.update());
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
    if (game.graphics().stopped()) {
      throw LostCard(config.game.history_folder);
    }
    part->show_buttons(sparks::shows_xbox(options, player ? &*player : nullptr), options.bottom_confirms.get());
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
    // Before the message: the player sends the log once they have read it.
    if (const auto *lost = dynamic_cast<const LostCard *>(&error)) {
      switchport::explain_lost_card(lost->history_folder());
    }
    if (!sparks::is_hidden_run()) {
      switchport::host::show_error(sparks::kProduct, error.what());
    }
    return 1;
  }
}
