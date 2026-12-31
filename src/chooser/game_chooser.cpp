#include "chooser/game_chooser.h"

#include "button_glyphs.h"
#include "snowdrop/pad_glyphs.h"

#include <SDL3/SDL.h>

#include <lucent/log.h>

#include <algorithm>
#include <charconv>
#include <cmath>
#include <format>
#include <stdexcept>
#include <utility>

namespace sparks::chooser {

namespace {

namespace glyphs = button_glyphs;
using switchport::input::ControllerState;

inline constexpr int kWindowWidth = 1280;
inline constexpr int kWindowHeight = 720;
inline constexpr double kStepsPerSecond = 60;
/// The seams do not jump over a longer pause.
inline constexpr double kMostSteps = 6;
inline constexpr float kBandStep = 0.12F;
/// How far a stick goes before it counts as a press to the side.
inline constexpr std::int32_t kStickPressed = switchport::input::kStickRange / 2;
/// Between pictures where the display does not set the pace.
inline constexpr Uint32 kUnpacedMilliseconds = 8;

[[noreturn]] void throw_sdl(std::string_view what) {
  throw std::runtime_error(std::format("{}: {}", what, SDL_GetError()));
}

/// The buttons, with the left stick to a side as that button.
std::uint64_t buttons_of(const ControllerState &state) {
  std::uint64_t buttons = state.buttons;
  if (state.left.x > kStickPressed) {
    buttons |= switchport::input::kRight;
  } else if (state.left.x < -kStickPressed) {
    buttons |= switchport::input::kLeft;
  }
  return buttons;
}

} // namespace

GameChooser::Video::Video() {
  if (!SDL_InitSubSystem(SDL_INIT_VIDEO)) {
    throw_sdl("no display");
  }
}

GameChooser::Video::~Video() {
  SDL_QuitSubSystem(SDL_INIT_VIDEO);
}

void GameChooser::Destroy::operator()(SDL_Window *window) const {
  SDL_DestroyWindow(window);
}

void GameChooser::Destroy::operator()(SDL_Renderer *renderer) const {
  SDL_DestroyRenderer(renderer);
}

void GameChooser::Destroy::operator()(SDL_Surface *surface) const {
  SDL_DestroySurface(surface);
}

GameChooser::GameChooser(std::vector<Shown> games,
                         std::size_t chosen,
                         PlayerOptions &options,
                         std::string_view window_title,
                         std::optional<ChooserTrial> trial)
    : games_(std::move(games)), options_(options), trial_(std::move(trial)), panels_(games_.size(), chosen),
      lit_(chosen) {
  if (trial_) {
    open_surface(*trial_);
  } else {
    open_window(window_title);
    controllers_ = std::make_unique<switchport::input::Controllers>();
    on_pad_ = SDL_HasGamepad();
  }
  stage_ = std::make_unique<Stage>(renderer_.get(), games_);
  lucent::info("picker", "on {}", games_[lit_].name);
}

GameChooser::~GameChooser() = default;

void GameChooser::open_window(std::string_view title) {
  window_.reset(SDL_CreateWindow(std::string(title).c_str(),
                                 kWindowWidth,
                                 kWindowHeight,
                                 SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY |
                                     (options_.full_screen.get() ? SDL_WINDOW_FULLSCREEN : 0U)));
  if (window_ == nullptr) {
    throw_sdl("the window for the choice of games cannot be opened");
  }
  renderer_.reset(SDL_CreateRenderer(window_.get(), nullptr));
  if (renderer_ == nullptr) {
    throw_sdl("the choice of games cannot be drawn");
  }
}

void GameChooser::open_surface(const ChooserTrial &trial) {
  surface_.reset(SDL_CreateSurface(trial.width, trial.height, SDL_PIXELFORMAT_ARGB8888));
  renderer_.reset(surface_ == nullptr ? nullptr : SDL_CreateSoftwareRenderer(surface_.get()));
  if (renderer_ == nullptr) {
    throw_sdl("the choice of games cannot be drawn");
  }
}

std::optional<std::size_t> GameChooser::run() {
  if (trial_) {
    return run_trial(*trial_);
  }
  const bool paced = SDL_SetRenderVSync(renderer_.get(), 1);
  auto drawn = std::chrono::steady_clock::now();
  double due = 1;
  while (take_events()) {
    take_controls();
    const int steps = static_cast<int>(due);
    due -= steps;
    for (int step = 0; step < steps; ++step) {
      advance();
    }
    draw();
    SDL_RenderPresent(renderer_.get());
    static_cast<void>(options_.update());
    if (opened()) {
      return lit_;
    }
    if (!paced) {
      SDL_Delay(kUnpacedMilliseconds);
    }
    const auto now = std::chrono::steady_clock::now();
    due = std::min(due + (std::chrono::duration<double>(now - drawn).count() * kStepsPerSecond), kMostSteps);
    drawn = now;
  }
  return std::nullopt;
}

std::optional<std::size_t> GameChooser::run_trial(const ChooserTrial &trial) {
  int picture = 0;
  for (const std::string &step : trial.steps) {
    int frames = 0;
    if (step == "left") {
      move(-1);
    } else if (step == "right") {
      move(1);
    } else if (step == "start") {
      start();
    } else if (step == "shot") {
      draw();
      SDL_RenderPresent(renderer_.get());
      const std::filesystem::path file = trial.folder / std::format("{}.bmp", picture++);
      if (!SDL_SaveBMP(surface_.get(), file.string().c_str())) {
        throw_sdl("a picture of the choice of games cannot be kept");
      }
    } else if (std::from_chars(step.data(), step.data() + step.size(), frames).ec == std::errc()) {
      for (; frames > 0; --frames) {
        advance();
      }
    } else {
      throw std::runtime_error("the choice of games has no step " + step);
    }
  }
  return opened() ? std::optional(lit_) : std::nullopt;
}

bool GameChooser::take_events() {
  SDL_Event event;
  while (SDL_PollEvent(&event)) {
    take_event(event);
  }
  return !closed_;
}

void GameChooser::take_event(const SDL_Event &event) {
  switch (event.type) {
  case SDL_EVENT_QUIT:
  case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
    closed_ = true;
    break;
  case SDL_EVENT_KEY_DOWN:
    on_pad_ = false;
    if (!event.key.repeat && (event.key.scancode == SDL_SCANCODE_F11 ||
                              (event.key.scancode == SDL_SCANCODE_RETURN && (event.key.mod & SDL_KMOD_ALT) != 0))) {
      options_.full_screen.set(!options_.full_screen.get());
      SDL_SetWindowFullscreen(window_.get(), options_.full_screen.get());
    }
    break;
  case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
    on_pad_ = true;
    break;
  case SDL_EVENT_GAMEPAD_AXIS_MOTION:
    on_pad_ = on_pad_ || std::abs(int{event.gaxis.value}) > kStickPressed;
    break;
  case SDL_EVENT_MOUSE_BUTTON_DOWN: {
    on_pad_ = false;
    const float density = SDL_GetWindowPixelDensity(window_.get());
    const std::size_t panel = panels_.panel_at(event.button.x * density, event.button.y * density);
    if (panel == lit_) {
      start();
    } else {
      light(panel);
    }
    break;
  }
  default:
    break;
  }
}

void GameChooser::take_controls() {
  controllers_->set_bottom_is_a(options_.bottom_confirms.get());
  controllers_->update();
  const std::uint64_t buttons = buttons_of(controllers_->sample().front());
  const std::uint64_t pressed = buttons & ~held_;
  held_ = buttons;
  if ((pressed & switchport::input::kLeft) != 0) {
    move(-1);
  }
  if ((pressed & switchport::input::kRight) != 0) {
    move(1);
  }
  if ((pressed & (std::uint64_t{switchport::input::kA} | std::uint64_t{switchport::input::kPlus})) != 0) {
    start();
  }
}

void GameChooser::light(std::size_t game) {
  if (starting_ || game == lit_) {
    return;
  }
  lit_ = game;
  panels_.choose(game);
  lucent::info("picker", "on {}", games_[lit_].name);
}

void GameChooser::move(int by) {
  const auto count = static_cast<std::ptrdiff_t>(games_.size());
  light(static_cast<std::size_t>((static_cast<std::ptrdiff_t>(lit_) + by + count) % count));
}

void GameChooser::start() {
  if (!starting_) {
    starting_ = true;
    panels_.open(lit_);
    lucent::info("picker", "picking {}", games_[lit_].name);
  }
}

void GameChooser::advance() {
  panels_.advance();
  if (starting_) {
    band_ = std::max(band_ - kBandStep, 0.0F);
  }
}

void GameChooser::draw() {
  int width = 0;
  int height = 0;
  SDL_GetCurrentRenderOutputSize(renderer_.get(), &width, &height);
  panels_.set_size(static_cast<float>(width), static_cast<float>(height));
  stage_->draw(panels_, hints(), band_);
}

std::vector<Hint> GameChooser::hints() const {
  if (!on_pad_) {
    return {{.picture = {}, .words = "Left and Right choose, Enter starts"}};
  }
  ShownButtons buttons = shown_buttons(options_, controllers_.get());
  const bool bottom = buttons.bottom_is_a;
  const bool console = buttons.look == ButtonLook::Switch;
  // Keys are not for a player at a controller, whatever the game's prompts are kept to.
  if (snowdrop::pad_glyphs(buttons) == nullptr) {
    buttons.look = ButtonLook::Xbox;
  }
  const snowdrop::PadGlyphs &shown = *snowdrop::pad_glyphs(buttons);
  // The bottom button is B on the console's controller.
  const std::span<const std::uint32_t> confirm =
      console ? std::span<const std::uint32_t>(bottom ? glyphs::kCutFaceB : glyphs::kCutFaceA)
              : (bottom ? shown.bottom : shown.right);
  return {{.picture = shown.cross_sideways, .words = {}},
          {.picture = {}, .words = "Choose"},
          {.picture = confirm, .words = {}},
          {.picture = {}, .words = "Start"}};
}

} // namespace sparks::chooser
