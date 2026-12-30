#pragma once

#include "button_glyphs.h"
#include "button_look.h"
#include "snowdrop/button_sheet.h"

namespace sparks::snowdrop {

/// The pictures of one make of controller, by the place of its buttons: `bottom` is an Xbox pad's A and a PlayStation
/// one's cross.
struct PadGlyphs {
  ButtonSheet::Glyph bottom;
  ButtonSheet::Glyph right;
  ButtonSheet::Glyph left;
  ButtonSheet::Glyph top;
  ButtonSheet::Glyph left_shoulder;
  ButtonSheet::Glyph right_shoulder;
  ButtonSheet::Glyph left_trigger;
  ButtonSheet::Glyph right_trigger;
  ButtonSheet::Glyph minus;
  ButtonSheet::Glyph plus;
  /// The whole controller, in colour.
  ButtonSheet::Glyph controller;
};
/// One of its buttons.
using PadButton = ButtonSheet::Glyph PadGlyphs::*;

inline constexpr PadGlyphs kXboxGlyphs{.bottom = button_glyphs::kFaceA,
                                       .right = button_glyphs::kFaceB,
                                       .left = button_glyphs::kFaceX,
                                       .top = button_glyphs::kFaceY,
                                       .left_shoulder = button_glyphs::kLb,
                                       .right_shoulder = button_glyphs::kRb,
                                       .left_trigger = button_glyphs::kLt,
                                       .right_trigger = button_glyphs::kRt,
                                       .minus = button_glyphs::kView,
                                       .plus = button_glyphs::kMenu,
                                       .controller = button_glyphs::kXboxController};
inline constexpr PadGlyphs kPlayStationGlyphs{.bottom = button_glyphs::kPlaystationFaceA,
                                              .right = button_glyphs::kPlaystationFaceB,
                                              .left = button_glyphs::kPlaystationFaceX,
                                              .top = button_glyphs::kPlaystationFaceY,
                                              .left_shoulder = button_glyphs::kPlaystationLb,
                                              .right_shoulder = button_glyphs::kPlaystationRb,
                                              .left_trigger = button_glyphs::kPlaystationLt,
                                              .right_trigger = button_glyphs::kPlaystationRt,
                                              .minus = button_glyphs::kPlaystationView,
                                              .plus = button_glyphs::kPlaystationMenu,
                                              .controller = button_glyphs::kPlaystationController};

/// Null for a look without a controller of this kind: the game's own pictures, or keys.
[[nodiscard]] constexpr const PadGlyphs *pad_glyphs(ButtonLook look) {
  switch (look) {
  case ButtonLook::Xbox:
    return &kXboxGlyphs;
  case ButtonLook::PlayStation:
    return &kPlayStationGlyphs;
  default:
    return nullptr;
  }
}

} // namespace sparks::snowdrop
