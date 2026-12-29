#include "setup_screen.h"

#include "accepted_files.h"
#include "file_judge.h"
#include "title.h"

#include <SDL3/SDL.h>
#include <lucent/log.h>
#include <setup_ui/setup_ui.h>

#include <algorithm>
#include <array>
#include <format>
#include <fstream>
#include <memory>
#include <mutex>
#include <span>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace sparks {

namespace fs = std::filesystem;

namespace {

struct Asked {
  std::string_view key;
  std::string_view name;
  std::string_view label;
  FileRole role;
  fs::path GameFiles::*file;
};
constexpr std::array kAsked{
    Asked{.key = "game",
          .name = "the game",
          .label = "The game (XCI or NSP)",
          .role = FileRole::Game,
          .file = &GameFiles::game},
    Asked{.key = "update",
          .name = "the update",
          .label = "Its last update (NSP)",
          .role = FileRole::Update,
          .file = &GameFiles::update},
    Asked{.key = "keys",
          .name = "prod.keys",
          .label = "The console's keys (prod.keys)",
          .role = FileRole::Keys,
          .file = &GameFiles::keys},
};

/// The system's file dialog. Its answer may come from another thread and after the screen is gone.
class FilePicker {
public:
  void open() {
    {
      const std::lock_guard lock(answer_->mutex);
      if (answer_->open) {
        return;
      }
      answer_->open = true;
    }
    static constexpr std::array kFilters{SDL_DialogFileFilter{.name = "Game files and keys", .pattern = "xci;nsp;keys"},
                                         SDL_DialogFileFilter{.name = "All files", .pattern = "*"}};
    // The callback gives its share of the answer back.
    auto *share = new std::shared_ptr<Answer>(answer_); // NOLINT(cppcoreguidelines-owning-memory)
    SDL_ShowOpenFileDialog(&FilePicker::chosen, share, nullptr, kFilters.data(), int{kFilters.size()}, nullptr, true);
  }

  /// What was chosen since the last call; throws `std::runtime_error` when there is no dialog to show.
  [[nodiscard]] std::vector<fs::path> take() {
    const std::lock_guard lock(answer_->mutex);
    if (!answer_->error.empty()) {
      throw std::runtime_error("the system has no file dialog: " + std::exchange(answer_->error, {}));
    }
    return std::exchange(answer_->files, {});
  }

private:
  struct Answer {
    std::mutex mutex;
    bool open = false;
    std::vector<fs::path> files;
    std::string error;
  };

  static void SDLCALL chosen(void *data, const char *const *files, int /*filter*/) {
    const std::unique_ptr<std::shared_ptr<Answer>> share(static_cast<std::shared_ptr<Answer> *>(data));
    Answer &answer = **share;
    const std::lock_guard lock(answer.mutex);
    answer.open = false;
    if (files == nullptr) {
      answer.error = SDL_GetError();
      return;
    }
    for (; *files != nullptr; ++files) {
      answer.files.emplace_back(*files);
    }
  }

  std::shared_ptr<Answer> answer_ = std::make_shared<Answer>();
};

/// What the player chose beside the three files that are asked for, and what earlier runs know.
struct Chosen {
  std::span<const KeptGame> kept;
  fs::path keys;
  std::vector<fs::path> add_ons;
  /// A game of an earlier run that the player added something to.
  const KeptGame *extended = nullptr;

  void take_add_on(const fs::path &file) {
    add_ons.push_back(file.parent_path());
    const Title *title = title_of_add_on(file);
    const auto known = std::ranges::find_if(kept, [title](const KeptGame &game) {
      return title != nullptr && game.title == title->word && game.files.present();
    });
    if (known != kept.end()) {
      extended = &*known;
    }
  }
};

setup_ui::Config screen(Chosen &chosen, const std::vector<fs::path> &missing, const Title *wanted) {
  setup_ui::Config config;
  config.title = "Sparks of Hope: Revamped";
  config.message = std::format("Choose your own copy of {}, its last update and your Switch's keys.",
                               wanted == nullptr ? "Sparks of Hope or Kingdom Battle" : wanted->name);
  if (!missing.empty()) {
    config.message =
        std::format("A file chosen before is not there now: {}. Connect its drive and start again, or choose anew.",
                    missing.front().string());
  }
  config.hint = "You can choose all three at once, or drop them here.\n"
                "Add-ons beside the game are found by themselves; from another folder, choose or drop one of them here.\n"
                "The other game can be added later in the game's options, under GAME FILES.";
  for (const AcceptedFile &file : kAcceptedFiles) {
    config.hint += std::format("\n{}: CRC32 {}", file.name, file.crc32);
  }
  config.footer = "The files stay where they are and are only read. Nothing is uploaded.";
  config.accepted_message = "The game opens. Starting.";
  config.placement = setup_ui::Placement::Adopt;
  for (const Asked &asked : kAsked) {
    config.files.push_back(
        {.key = std::string(asked.key), .name = std::string(asked.name), .label = std::string(asked.label)});
  }
  config.identify = [&chosen](const fs::path &path, std::string &reason) {
    const FileRole role = recognise(path, chosen.keys, reason);
    if (role == FileRole::Keys) {
      chosen.keys = path;
    } else if (role == FileRole::AddOn) {
      chosen.take_add_on(path);
    }
    const auto asked = std::ranges::find(kAsked, role, &Asked::role);
    return asked == kAsked.end() ? std::string() : std::string(asked->key);
  };
  return config;
}

GameFiles gather(std::span<const setup_ui::StagedFile> chosen) {
  GameFiles files;
  for (const setup_ui::StagedFile &file : chosen) {
    if (const auto asked = std::ranges::find(kAsked, file.spec.key, &Asked::key); asked != kAsked.end()) {
      files.*asked->file = file.path;
    }
  }
  return files;
}

void choose(setup_ui::Session &session, const std::vector<fs::path> &files, Chosen &chosen) {
  std::string refused;
  session.add_selected(files, refused);
  if (!refused.empty()) {
    lucent::info("setup", "{}", refused);
  }
  if (const KeptGame *game = std::exchange(chosen.extended, nullptr)) {
    session.add_selected({game->files.keys, game->files.game, game->files.update}, refused);
  }
}

setup_ui::ViewOptions view_options(const setup_ui::Session &session, const std::optional<SetupTrial> &trial) {
  setup_ui::ViewOptions options;
  options.window_title = session.config().title;
  if (trial) {
    options.width = trial->width;
    options.height = trial->height;
    options.density_ratio = 1;
    options.offscreen = true;
  }
  return options;
}

void keep_picture(setup_ui::View &view, const fs::path &file) {
  std::vector<std::uint32_t> pixels;
  int width = 0;
  int height = 0;
  if (!view.capture(pixels, width, height)) {
    throw std::runtime_error("no picture of the setup screen");
  }
  std::ofstream(file, std::ios::binary)
      .write(reinterpret_cast<const char *>(pixels.data()),
             static_cast<std::streamsize>(pixels.size() * sizeof(std::uint32_t)));
}

} // namespace

std::optional<GameFiles> ask_for_game_files(const std::vector<KeptGame> &kept,
                                            const std::vector<fs::path> &missing,
                                            const Title *wanted,
                                            const std::optional<SetupTrial> &trial) {
  GameFiles files;
  Chosen beside{.kept = kept, .keys = {}, .add_ons = {}};
  setup_ui::Session session(
      screen(beside, missing, wanted), {}, [&files, &beside](const std::vector<setup_ui::StagedFile> &chosen) {
        files = gather(chosen);
        files.add_ons = beside.add_ons;
        return judge(files);
      });
  if (std::error_code none; !kept.empty() && fs::is_regular_file(kept.back().files.keys, none)) {
    choose(session, {kept.back().files.keys}, beside);
  }
  setup_ui::View view(session, view_options(session, trial));
  if (!view.open()) {
    throw std::runtime_error("the screen that asks for the game cannot open: " + view.last_error());
  }
  if (trial) {
    choose(session, trial->chosen, beside);
    session.validate_if_ready();
    view.frame();
    keep_picture(view, trial->picture);
    return session.status() == setup_ui::Status::Accepted ? std::optional(files) : std::nullopt;
  }
  FilePicker picker;
  while (view.running()) {
    for (const setup_ui::Request &request : view.poll()) {
      if (request.kind == setup_ui::RequestKind::Browse) {
        picker.open();
      } else if (request.kind == setup_ui::RequestKind::Cancel) {
        return std::nullopt;
      }
    }
    if (const std::vector<fs::path> chosen = picker.take(); !chosen.empty()) {
      choose(session, chosen, beside);
    }
    session.validate_if_ready();
    view.frame();
    if (session.status() == setup_ui::Status::Accepted) {
      return files;
    }
  }
  return std::nullopt;
}

} // namespace sparks
