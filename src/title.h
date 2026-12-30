#pragma once

#include "button_look.h"
#include "files_request.h"
#include "known_build.h"
#include "player_options.h"
#include "quit_entry.h"
#include "snowdrop/title_art.h"
#include "updates.h"

#include "switchport/game/game.h"

#include <cstdint>
#include <filesystem>
#include <memory>
#include <span>
#include <string>
#include <string_view>

namespace sparks {

/// The console's threads for the work of a picture, one for each core a game gets.
inline constexpr std::uint32_t kConsoleWorkers = 3;

/// What the port adds to one game's own program, for as long as it runs.
class TitlePart {
public:
  TitlePart() = default;
  virtual ~TitlePart() = default;
  TitlePart(const TitlePart &) = delete;
  TitlePart &operator=(const TitlePart &) = delete;

  /// The most pictures a second, from the game's next one on.
  virtual void limit_frames(float pictures_per_second) = 0;
  /// How many lines the game's pictures have, from one of the next ones on where the port can.
  virtual void size_pictures(long lines) = 0;
  /// Whether FSR enlarges the scene, from one of the next pictures on.
  virtual void upscale(Upscaling upscaling) = 0;
  /// The console's name of the language the game speaks from now on. Kingdom Battle has a menu of its own for that.
  virtual void speak(const std::string & /*language*/) {}
  /// Which pictures of buttons the game shows, and whether the controller's bottom button is its A.
  virtual void show_buttons(ButtonLook look, bool bottom_is_a) = 0;
  /// Ends what plays before the title, for a game where the port can.
  virtual void skip_opening() {}
  /// What the game is doing, such as "main menu" or "playing"; "unknown" for a game whose stages the port does not
  /// know.
  [[nodiscard]] virtual std::string_view stage() const {
    return "unknown";
  }
  /// Goes from the main menu into a saved file, counted from 0. False when the game is not at its menu or cannot do it.
  virtual bool start_file(std::uint32_t /*file*/) {
    return false;
  }
};

/// What a title's part works with. All of it outlives the part.
struct TitleSetup {
  switchport::Game &game;
  PlayerOptions &options;
  /// Null when the port does not look for its own updates.
  Updates *updates;
  QuitEntry &quit;
  /// Null when the files are not the player's to choose here, as when a launcher names them.
  FilesRequest *files;
  std::uint32_t workers;
  /// Of the first pictures.
  long picture_lines;
};

/// One of the games the port plays.
struct Title {
  std::uint64_t program_id;
  /// After "Mario + Rabbids".
  std::string_view name;
  std::string_view window_title;
  /// Its name on the command line and in files.
  std::string_view word;
  /// Where its saves, its history and its list of what to translate are, within the port's folders. The first game's is
  /// empty: its files lie in the port's folders themselves.
  std::string_view folder;
  /// The most threads its engine can use for a picture, which is what it gets.
  std::uint32_t most_workers;
  /// The version the port plays.
  KnownBuild build;
  /// What stands for it where the player chooses between the games.
  snowdrop::TitleArt art;
  /// Before the game starts. Throws `std::runtime_error` when the program is not the version the port knows.
  std::unique_ptr<TitlePart> (*make_part)(const TitleSetup &setup);
};

/// All of them.
[[nodiscard]] std::span<const Title *const> titles();
/// Null for a game the port does not play.
[[nodiscard]] const Title *find_title(std::uint64_t program_id);

/// Null for no title's word.
[[nodiscard]] const Title *title_named(std::string_view word);
/// Its place among `titles()`.
[[nodiscard]] long place_of(const Title &title);

/// The title of a game's packages. Throws `std::runtime_error` for a game the port does not play.
[[nodiscard]] const Title &title_of(const std::filesystem::path &key_file,
                                    std::span<const std::filesystem::path> packages);

} // namespace sparks
