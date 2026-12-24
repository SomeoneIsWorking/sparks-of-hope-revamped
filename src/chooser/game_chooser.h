#pragma once

#include "chooser/panels.h"
#include "chooser/stage.h"
#include "chooser/trial.h"
#include "player_options.h"

#include "switchport/input/controllers.h"

#include <SDL3/SDL_events.h>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace sparks::chooser {

/// The player's games side by side, of which they start one. See docs/game-chooser.md.
class GameChooser {
public:
  /// `chosen` is the first one lit; `options` outlives this. Throws `std::runtime_error` when it cannot be shown.
  GameChooser(std::vector<Shown> games,
              std::size_t chosen,
              PlayerOptions &options,
              std::string_view window_title,
              std::optional<ChooserTrial> trial);
  ~GameChooser();
  GameChooser(const GameChooser &) = delete;
  GameChooser &operator=(const GameChooser &) = delete;

  /// Which game the player starts; nothing when they closed the window. The window stays with its last picture.
  [[nodiscard]] std::optional<std::size_t> run();

private:
  struct Video {
    Video();
    ~Video();
    Video(const Video &) = delete;
    Video &operator=(const Video &) = delete;
  };
  struct Destroy {
    void operator()(SDL_Window *window) const;
    void operator()(SDL_Renderer *renderer) const;
    void operator()(SDL_Surface *surface) const;
  };

  void open_window(std::string_view title);
  void open_surface(const ChooserTrial &trial);
  std::optional<std::size_t> run_trial(const ChooserTrial &trial);

  /// False once the player closed the window.
  bool take_events();
  void take_event(const SDL_Event &event);
  void take_controls();
  void light(std::size_t game);
  void move(int by);
  void start();

  void advance();
  void draw();
  [[nodiscard]] bool opened() const {
    return starting_ && panels_.settled();
  }
  [[nodiscard]] std::vector<Hint> hints() const;

  Video video_;
  std::vector<Shown> games_;
  PlayerOptions &options_;
  std::optional<ChooserTrial> trial_;
  std::unique_ptr<SDL_Window, Destroy> window_;
  std::unique_ptr<SDL_Surface, Destroy> surface_;
  std::unique_ptr<SDL_Renderer, Destroy> renderer_;
  std::unique_ptr<switchport::input::Controllers> controllers_;
  std::unique_ptr<Stage> stage_;
  Panels panels_;
  std::size_t lit_;
  bool starting_ = false;
  bool closed_ = false;
  /// The last thing the player touched was a controller.
  bool on_pad_ = false;
  /// Buttons held at the last look; one held since before the start does nothing.
  std::uint64_t held_ = ~std::uint64_t{0};
  float band_ = 1;
};

} // namespace sparks::chooser
