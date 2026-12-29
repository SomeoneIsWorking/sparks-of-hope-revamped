#pragma once

#include "button_look.h"
#include "snowdrop/button_sheet.h"

#include "switchport/game/game.h"

#include <atomic>
#include <cstdint>
#include <functional>
#include <vector>

namespace sparks::snowdrop {

/// Which pictures of buttons the player sees.
struct ShownButtons {
  ButtonLook look;
  /// The controller's bottom button is the game's A, not the right one.
  bool bottom_is_a;
  bool operator==(const ShownButtons &) const = default;
};

/// One of the game's square ASTC pictures with buttons on it.
struct ButtonPicture {
  /// The size of its square blocks.
  std::uint32_t block;
  std::uint32_t size;
  /// The hash of its largest level, which tells it.
  std::uint64_t content;
  std::function<void(ButtonSheet &sheet, ShownButtons shown)> redraw;
};

/// Changes the game's pictures of buttons to those of the player's controller. See docs/button-pictures.md.
class ButtonPictures {
public:
  /// Before the game starts, which outlives this.
  ButtonPictures(switchport::Game &game, std::vector<ButtonPicture> pictures);
  ButtonPictures(const ButtonPictures &) = delete;
  ButtonPictures &operator=(const ButtonPictures &) = delete;

  /// They change at once.
  void show(ShownButtons shown);

private:
  switchport::nvn::RedrawnPictures &pictures_;
  std::atomic<ShownButtons> shown_{ShownButtons{.look = ButtonLook::Switch, .bottom_is_a = false}};
};

} // namespace sparks::snowdrop
