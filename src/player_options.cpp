#include "player_options.h"

#include "switchport/input/controllers.h"

#include <lucent/log.h>

#include <stdexcept>
#include <utility>

namespace sparks {

namespace {

inline constexpr long kLeastFrameRate = 30;

ButtonLook look_of(const PlayerOptions &options, const switchport::input::Controllers *controllers) {
  switch (static_cast<ButtonStyle>(options.button_style.get())) {
  case ButtonStyle::Xbox:
    return ButtonLook::Xbox;
  case ButtonStyle::Switch:
    return ButtonLook::Switch;
  case ButtonStyle::Keyboard:
    return ButtonLook::Keyboard;
  case ButtonStyle::PlayStation:
    return ButtonLook::PlayStation;
  default:
    if (controllers == nullptr) {
      return ButtonLook::Xbox;
    }
    if (controllers->keyboard_used_last()) {
      return ButtonLook::Keyboard;
    }
    switch (controllers->first_kind()) {
    case switchport::input::PadKind::Console:
      return ButtonLook::Switch;
    case switchport::input::PadKind::PlayStation:
      return ButtonLook::PlayStation;
    default:
      return ButtonLook::Xbox;
    }
  }
}

} // namespace

PlayerOptions::PlayerOptions(std::filesystem::path file) : file_(std::move(file)) {
  for_each([](auto &option) {
    lucent::cvar::register_var(option.kept_);
  });
  if (std::filesystem::exists(file_)) {
    lucent::cvar::load_file(file_.string().c_str());
  }
  for_each([](auto &option) {
    option.take_kept();
  });
  if (frame_rate.get() < kLeastFrameRate) {
    throw std::runtime_error("the frame rate (SPARKS_FRAME_LIMIT) is at least 30");
  }
  const long lines = picture_lines.get();
  if (lines != kWindowLines && (lines < kLeastLines || lines > kMostLines)) {
    throw std::runtime_error(
        "the lines of a picture (SPARKS_PICTURE_LINES) are 720 to 2160, or 0 for those of the window");
  }
  if (upscaling.get() < static_cast<long>(Upscaling::Off) ||
      upscaling.get() > static_cast<long>(Upscaling::UltraPerformance)) {
    throw std::runtime_error("the upscaling (SPARKS_PICTURE_UPSCALING) is 0 to 4");
  }
}

float scene_part(Upscaling upscaling) {
  switch (upscaling) {
  case Upscaling::Quality:
    return 1 / 1.5F;
  case Upscaling::Balanced:
    return 1 / 1.7F;
  case Upscaling::Performance:
    return 1 / 2.0F;
  case Upscaling::UltraPerformance:
    return 1 / 3.0F;
  default:
    return 1;
  }
}

PlayerOptions::~PlayerOptions() {
  for_each([](auto &option) {
    lucent::cvar::unregister_var(option.kept_);
  });
}

bool PlayerOptions::update() {
  bool changed = false;
  for_each([&changed](auto &option) {
    changed = option.keep() || changed;
  });
  if (changed && !lucent::cvar::save_file(file_.string().c_str())) {
    lucent::warn("options", "the player's options cannot be kept in {}", file_.string());
  }
  return changed;
}

ShownButtons shown_buttons(const PlayerOptions &options, const switchport::input::Controllers *controllers) {
  return {.look = look_of(options, controllers),
          .art = static_cast<ButtonArt>(options.button_art.get()),
          .bottom_is_a = options.bottom_confirms.get()};
}

} // namespace sparks
