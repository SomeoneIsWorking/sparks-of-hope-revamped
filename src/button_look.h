#pragma once

#include <cstdint>

namespace sparks {

/// Whose buttons the game's prompts show.
enum class ButtonLook : std::uint8_t { Switch, Xbox, PlayStation, Keyboard };

/// Who drew the pictures: Kenney's Input Prompts, or the ones made for the ports, with outlines.
enum class ButtonArt : std::uint8_t { Kenney, Outlined };

/// Which pictures of buttons the player sees. Four bytes, so that threads can exchange it at once.
struct alignas(4) ShownButtons {
  ButtonLook look = ButtonLook::Switch;
  ButtonArt art = ButtonArt::Kenney;
  /// The controller's bottom button is the game's A, not the right one.
  bool bottom_is_a = false;
  bool operator==(const ShownButtons &) const = default;
};

} // namespace sparks
