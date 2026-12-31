#pragma once

#include "button_look.h"
#include "snowdrop/button_sheet.h"

#include "switchport/input/keyboard.h"

namespace sparks::snowdrop {

using switchport::input::DirectionKeys;

/// The keys of one prompt: one, the two of a line, or all four of a cross or stick; the others are unknown.
constexpr DirectionKeys one_key(SDL_Scancode key) {
  return {.left = key, .right = SDL_SCANCODE_UNKNOWN, .up = SDL_SCANCODE_UNKNOWN, .down = SDL_SCANCODE_UNKNOWN};
}
constexpr DirectionKeys key_for(switchport::input::Button button) {
  return one_key(switchport::input::key_of(button));
}
constexpr DirectionKeys sideways(const DirectionKeys &keys) {
  return {.left = keys.left, .right = keys.right, .up = SDL_SCANCODE_UNKNOWN, .down = SDL_SCANCODE_UNKNOWN};
}
constexpr DirectionKeys upright(const DirectionKeys &keys) {
  return {.left = SDL_SCANCODE_UNKNOWN, .right = SDL_SCANCODE_UNKNOWN, .up = keys.up, .down = keys.down};
}
/// The keys of the cross of direction buttons.
inline constexpr DirectionKeys kCrossKeys = {.left = switchport::input::key_of(switchport::input::kLeft),
                                             .right = switchport::input::key_of(switchport::input::kRight),
                                             .up = switchport::input::key_of(switchport::input::kUp),
                                             .down = switchport::input::key_of(switchport::input::kDown)};

/// Puts the pictures of keys in place of a button's. The place is 128 texels wide. See docs/button-pictures.md.
void draw_keys(ButtonSheet &sheet, const Place &place, const DirectionKeys &keys, ButtonArt art);

} // namespace sparks::snowdrop
