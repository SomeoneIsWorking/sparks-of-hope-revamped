#include "config.h"
#include "control_channel.h"
#include "game_choice.h"
#include "game_language.h"
#include "game_library.h"
#include "help.h"
#include "picture_lines.h"
#include "play_sample.h"
#include "player_input.h"
#include "player_options.h"
#include "title.h"
#include "updates.h"

#include "switchport/host/window.h"
#include "switchport/input/controllers.h"
#include "switchport/services/languages.h"

#include <lucent/log.h>
#include <lucent/text.h>

#include <chrono>
#include <exception>
#include <filesystem>
#include <format>
#include <memory>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

namespace {

constexpr std::string_view kHelp =
    "Plays Mario + Rabbids Sparks of Hope or Kingdom Battle from the original game's files.\n\n"
    "  --game=<file>    the game, XCI or NSP\n"
    "  --update=<file>  its last update, NSP\n"
    "  --keys=<file>    prod.keys of the Switch\n"
    "  --add-on=<path>  an add-on or a folder of them; those beside the game are found\n"
    "  --title <name>   sparks-of-hope or kingdom-battle, without asking which\n"
    "  --choose-files   ask for a game's files again, or for the other game's\n\n"
    "Without the three files a window asks for them the first time. With both games\n"
    "the choice comes at each start.\n";
/// How the program ends when its command line is wrong.
constexpr int kBadArgument = 2;
/// After this many pictures the game runs, so this version works.
constexpr std::uint64_t kWorkingPictures = 50;
/// How often the player's input is read.
constexpr std::chrono::milliseconds kInputPeriod{4};

/// The graphics card went away under the game.
class LostCard : public std::runtime_error {
public:
  LostCard(std::filesystem::path history_folder, std::filesystem::path log_file)
      : std::runtime_error("The graphics card stopped answering, so the game had to end."),
        history_folder_(std::move(history_folder)), log_file_(std::move(log_file)) {}
  /// Finds out what it can, keeps the log where the next start leaves it, and returns the words for the player.
  [[nodiscard]] std::string explain() const {
    const std::string cause = switchport::explain_lost_card(history_folder_);
    lucent::error("trial", "{}", cause);
    std::string words = std::format("{}\n\nWhat was found: {}.\n\nA newer graphics driver may help.", what(), cause);
    if (!log_file_.empty()) {
      const std::filesystem::path kept = log_file_.parent_path() / "graphics-card-lost.log";
      std::error_code failed;
      std::filesystem::copy_file(log_file_, kept, std::filesystem::copy_options::overwrite_existing, failed);
      words += std::format(" Please report it with this file:\n{}", lucent::text::utf8(failed ? log_file_ : kept));
    }
    return words;
  }

private:
  std::filesystem::path history_folder_;
  std::filesystem::path log_file_;
};

/// Gives the options to those who follow them while the game runs.
void apply(const sparks::PlayerOptions &options, sparks::TitlePart &part, switchport::host::Window *window) {
  part.limit_frames(static_cast<float>(options.frame_rate.get()));
  part.upscale(static_cast<sparks::Upscaling>(options.upscaling.get()));
  if (window != nullptr) {
    window->set_fullscreen(options.full_screen.get());
  }
}

enum class End : std::uint8_t { Closed, StartAgain };

End run(sparks::Config config) {
  sparks::PlayerOptions options(config.options_file);
  if (config.big_picture) {
    options.full_screen.set_for_this_run(true);
  }
  const std::vector<sparks::OwnedGame> games = sparks::find_games(config, options);
  if (games.empty()) {
    return End::Closed;
  }
  sparks::GameChoice choice(config, options, games);
  const sparks::OwnedGame *chosen = choice.make();
  if (chosen == nullptr) {
    return End::Closed;
  }
  const sparks::Title &title = *chosen->title;
  config.use(*chosen);
  if (config.game.languages.empty()) {
    config.game.languages = sparks::wanted_languages(options.language.get());
  }
  std::optional<switchport::host::Window> window;
  if (!config.game.hidden || switchport::host::Window::available()) {
    window.emplace(switchport::host::WindowOptions{.title = std::string(title.window_title),
                                                   .fullscreen = options.full_screen.get(),
                                                   .hidden = config.game.hidden});
  } else {
    lucent::info("window", "no display, so pictures only reach the control channel");
  }
  choice.close_window();
  // Nobody plays a hidden run, so the pads of the desktop's user are not for it.
  std::optional<switchport::input::Controllers> player;
  if (!config.game.hidden) {
    player.emplace();
  }
  sparks::PlayerInput input(player ? &*player : nullptr);
  switchport::Game game(config.game, input, window ? &*window : nullptr);
  std::optional<sparks::Updates> updates;
  if (!self_update::started_by_launcher()) {
    updates.emplace(config.data_folder, config.release_server);
    if (options.look_for_updates.get()) {
      updates->look_quietly();
    }
  }
  const auto window_size = [&window] {
    return window ? window->size() : switchport::host::PixelSize{};
  };
  sparks::PictureLines lines(options.picture_lines.get(), window_size());
  sparks::QuitEntry quit;
  sparks::FilesRequest files;
  const std::unique_ptr<sparks::TitlePart> part = title.make_part({.game = game,
                                                                   .options = options,
                                                                   .updates = updates ? &*updates : nullptr,
                                                                   .quit = quit,
                                                                   .files = config.asks_for_files() ? &files : nullptr,
                                                                   .workers = config.game.cores,
                                                                   .picture_lines = lines.get()});
  apply(options, *part, nullptr);
  const sparks::ControlChannel control(config.control_port,
                                       game,
                                       input,
                                       files,
                                       *part,
                                       options,
                                       updates ? &*updates : nullptr,
                                       window ? &*window : nullptr);
  lucent::info("sparks", "{} {} in the port {}", title.name, game.version(), sparks::port_version());
  long language = options.language.get();
  sparks::PlaySample sample;
  const switchport::kernel::RunningProgram running = game.run();
  while (!game.process().wait(kInputPeriod)) {
    if ((window && !window->update()) || quit.wanted()) {
      break;
    }
    if (updates && updates->wants_restart()) {
      options.resume.set(true);
      static_cast<void>(options.update());
      break;
    }
    if (files.take()) {
      input.rest();
      const std::optional<sparks::ChosenGame> added = sparks::add_game(config, [&] {
        return (!window || window->open()) && !game.process().wait(std::chrono::milliseconds(0));
      });
      input.wake();
      if (added && added->now) {
        options.last_title.set(place_of(*added->game.title));
        options.resume.set(true);
        static_cast<void>(options.update());
        return End::StartAgain;
      }
    }
    if (game.graphics().presented() >= kWorkingPictures) {
      self_update::confirm_started();
    }
    if (sample.due(part->stage(), sparks::PlaySample::Clock::now())) {
      game.graphics().sample_frame();
    }
    if (options.update()) {
      apply(options, *part, window ? &*window : nullptr);
      if (const long wanted = options.language.get(); wanted != language) {
        language = wanted;
        part->speak(switchport::services::closest_language(
            {.offered = game.languages(), .wanted = sparks::wanted_languages(language)}));
      }
    } else if (window) {
      options.full_screen.set(window->fullscreen());
    }
    lines.follow(options.picture_lines.get(), window_size(), sparks::PictureLines::Clock::now());
    part->size_pictures(lines.get());
    if (player) {
      player->set_bottom_is_a(options.bottom_confirms.get());
      player->update();
    }
    if (input.take_confirm()) {
      part->skip_opening();
    }
    if (game.graphics().stopped()) {
      throw LostCard(config.game.history_folder, config.log_file);
    }
    part->show_buttons(sparks::shown_look(options, player ? &*player : nullptr), options.bottom_confirms.get());
  }
  if (game.process().faulted()) {
    throw std::runtime_error("The game stopped because of an error. The log has the details.");
  }
  return End::Closed;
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
    try {
      return run(std::move(config)) == End::StartAgain ? self_update::start_again(0) : self_update::finish(0);
    } catch (const LostCard &lost) {
      throw std::runtime_error(lost.explain());
    }
  } catch (const std::exception &error) {
    lucent::error("sparks", "{}", error.what());
    if (!sparks::is_hidden_run()) {
      switchport::host::show_error(sparks::kProduct, error.what());
    }
    return dynamic_cast<const sparks::BadArgument *>(&error) != nullptr ? kBadArgument : 1;
  }
}
