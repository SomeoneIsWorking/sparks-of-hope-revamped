#pragma once

#include "button_look.h"
#include "game_language.h"

#include <lucent/cvar.hpp>

#include <atomic>
#include <cstdint>
#include <filesystem>

namespace switchport::input {
class Controllers;
}

namespace sparks {

/// The console's lines of a picture on a television.
inline constexpr long kConsoleLines = 1080;
inline constexpr long kLeastLines = 720;
inline constexpr long kMostLines = 2160;
/// The choice of as many lines as the window has room for.
inline constexpr long kWindowLines = 0;

/// One choice of the player. The game's threads read and set it, the main thread keeps it.
template <typename Value> class Option {
public:
  Option(const char *name, Value first) : kept_(name, first), first_(first), chosen_(first) {}

  [[nodiscard]] Value get() const {
    return chosen_;
  }
  void set(Value value) {
    chosen_ = value;
  }
  /// The choice for this run alone, which the file does not keep.
  void set_for_this_run(Value value) {
    kept_.set(value, lucent::cvar::Layer::Override);
    chosen_ = value;
  }
  void reset() {
    chosen_ = first_;
  }

private:
  friend class PlayerOptions;

  void take_kept() {
    chosen_ = kept_.get();
  }
  /// True if the choice changed since the last call.
  bool keep() {
    const Value value = chosen_;
    if (kept_.get() == value) {
      return false;
    }
    kept_.set(value);
    if (kept_.get() != value) {
      // The environment asked for something else, and the player's choice comes after it.
      kept_.set(value, lucent::cvar::Layer::Runtime);
    }
    return true;
  }

  lucent::cvar::Var<Value> kept_;
  Value first_;
  std::atomic<Value> chosen_;
};

/// Which pictures the game shows for buttons.
enum class ButtonStyle : std::uint8_t { Automatic, Xbox, Switch, Keyboard, PlayStation };

/// Whether FSR enlarges the scene, and from how much smaller a one.
enum class Upscaling : std::uint8_t { Off, Quality, Balanced, Performance, UltraPerformance };
/// The part of the picture's width and height a scene is drawn at.
[[nodiscard]] float scene_part(Upscaling upscaling);

/// What the player chose for the port itself, kept in a file of its own. See docs/settings-menu.md.
class PlayerOptions {
public:
  /// Reads the file, then what the environment overrides for this run. Throws `std::runtime_error` on a value that
  /// cannot be.
  explicit PlayerOptions(std::filesystem::path file);
  ~PlayerOptions();
  PlayerOptions(const PlayerOptions &) = delete;
  PlayerOptions &operator=(const PlayerOptions &) = delete;

  Option<bool> full_screen{"fullscreen", false};
  /// The most pictures a second.
  Option<long> frame_rate{"frame.limit", 60};
  /// The height of the pictures the game draws, from one of its next ones on, or `kWindowLines`.
  Option<long> picture_lines{"picture.lines", kWindowLines};
  /// An `Upscaling`, from one of the next pictures on.
  Option<long> upscaling{"picture.upscaling", static_cast<long>(Upscaling::Off)};
  /// The number of a `GameLanguage` or `kComputerLanguage`.
  Option<long> language{"game.language", kComputerLanguage};
  /// A `ButtonStyle`.
  Option<long> button_style{"button.style", static_cast<long>(ButtonStyle::Automatic)};
  /// A `ButtonArt`.
  Option<long> button_art{"button.art", static_cast<long>(ButtonArt::Kenney)};
  /// The port asks for a newer version of itself once a day.
  Option<bool> look_for_updates{"updates.look", true};
  /// The bottom button of the four confirms, not the right one.
  Option<bool> bottom_confirms{"button.bottom_confirms", false};
  /// The place among `titles()` of the game played last, which the choice of games starts at.
  Option<long> last_title{"title.last", 0};
  /// The next start plays that game without asking: it is a restart of the port.
  Option<bool> resume{"title.resume", false};

  /// Keeps what changed since the last call; true if anything did. For the main thread.
  [[nodiscard]] bool update();

private:
  template <typename Do> void for_each(Do &&action) {
    action(full_screen);
    action(frame_rate);
    action(picture_lines);
    action(upscaling);
    action(language);
    action(button_style);
    action(button_art);
    action(look_for_updates);
    action(bottom_confirms);
    action(last_title);
    action(resume);
  }

  std::filesystem::path file_;
};

/// Which buttons to show: whose, by the player's choice or else by what was used last. `controllers` may be null.
[[nodiscard]] ShownButtons shown_buttons(const PlayerOptions &options,
                                         const switchport::input::Controllers *controllers);

} // namespace sparks
