#pragma once

#include "switchport/game/game.h"

#include <atomic>
#include <cstdint>
#include <span>

namespace sparks::sparks_of_hope {

/// Changes the game's pictures of buttons to those of the player's controller. See docs/button-pictures.md.
class ButtonPictures {
public:
  /// Before the game starts, which outlives this.
  explicit ButtonPictures(switchport::Game &game);
  ButtonPictures(const ButtonPictures &) = delete;
  ButtonPictures &operator=(const ButtonPictures &) = delete;

  /// Which pictures, and whether the bottom button is the game's A. They change at once.
  void show(bool xbox, bool bottom_is_a);

private:
  struct Shown {
    bool xbox;
    bool bottom_is_a;
    bool operator==(const Shown &) const = default;
  };

  void add(std::uint32_t size,
           std::uint64_t content,
           void (ButtonPictures::*redraw)(std::span<std::uint8_t>, std::uint32_t) const);
  void redraw_buttons(std::span<std::uint8_t> texels, std::uint32_t width) const;
  void redraw_sections(std::span<std::uint8_t> texels, std::uint32_t width) const;

  switchport::nvn::RedrawnPictures &pictures_;
  std::atomic<Shown> shown_{Shown{.xbox = false, .bottom_is_a = false}};
};

} // namespace sparks::sparks_of_hope
