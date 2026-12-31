#pragma once

#include "button_glyphs.h"
#include "button_look.h"
#include "snowdrop/button_sheet.h"

namespace sparks::snowdrop {

/// The pictures of one make of controller by one hand, by the place of its buttons: `bottom` is an Xbox pad's A and a
/// PlayStation one's cross.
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
  /// The four direction buttons, at rest and with those lit that are meant.
  ButtonSheet::Glyph cross;
  ButtonSheet::Glyph cross_left;
  ButtonSheet::Glyph cross_right;
  ButtonSheet::Glyph cross_up;
  ButtonSheet::Glyph cross_down;
  ButtonSheet::Glyph cross_sideways;
  ButtonSheet::Glyph cross_upright;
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
                                       .cross = button_glyphs::kDpad,
                                       .cross_left = button_glyphs::kDpadLeft,
                                       .cross_right = button_glyphs::kDpadRight,
                                       .cross_up = button_glyphs::kDpadUp,
                                       .cross_down = button_glyphs::kDpadDown,
                                       .cross_sideways = button_glyphs::kDpadHorizontal,
                                       .cross_upright = button_glyphs::kDpadVertical,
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
                                              .cross = button_glyphs::kDpad,
                                              .cross_left = button_glyphs::kDpadLeft,
                                              .cross_right = button_glyphs::kDpadRight,
                                              .cross_up = button_glyphs::kDpadUp,
                                              .cross_down = button_glyphs::kDpadDown,
                                              .cross_sideways = button_glyphs::kDpadHorizontal,
                                              .cross_upright = button_glyphs::kDpadVertical,
                                              .controller = button_glyphs::kPlaystationController};
inline constexpr PadGlyphs kKenneyXboxGlyphs{.bottom = button_glyphs::kKenneyXboxFaceA,
                                             .right = button_glyphs::kKenneyXboxFaceB,
                                             .left = button_glyphs::kKenneyXboxFaceX,
                                             .top = button_glyphs::kKenneyXboxFaceY,
                                             .left_shoulder = button_glyphs::kKenneyXboxLb,
                                             .right_shoulder = button_glyphs::kKenneyXboxRb,
                                             .left_trigger = button_glyphs::kKenneyXboxLt,
                                             .right_trigger = button_glyphs::kKenneyXboxRt,
                                             .minus = button_glyphs::kKenneyXboxView,
                                             .plus = button_glyphs::kKenneyXboxMenu,
                                             .cross = button_glyphs::kKenneyXboxDpad,
                                             .cross_left = button_glyphs::kKenneyXboxDpadLeft,
                                             .cross_right = button_glyphs::kKenneyXboxDpadRight,
                                             .cross_up = button_glyphs::kKenneyXboxDpadUp,
                                             .cross_down = button_glyphs::kKenneyXboxDpadDown,
                                             .cross_sideways = button_glyphs::kKenneyXboxDpadHorizontal,
                                             .cross_upright = button_glyphs::kKenneyXboxDpadVertical,
                                             .controller = button_glyphs::kXboxController};
inline constexpr PadGlyphs kKenneyPlayStationGlyphs{.bottom = button_glyphs::kKenneyPlaystationFaceA,
                                                    .right = button_glyphs::kKenneyPlaystationFaceB,
                                                    .left = button_glyphs::kKenneyPlaystationFaceX,
                                                    .top = button_glyphs::kKenneyPlaystationFaceY,
                                                    .left_shoulder = button_glyphs::kKenneyPlaystationLb,
                                                    .right_shoulder = button_glyphs::kKenneyPlaystationRb,
                                                    .left_trigger = button_glyphs::kKenneyPlaystationLt,
                                                    .right_trigger = button_glyphs::kKenneyPlaystationRt,
                                                    .minus = button_glyphs::kKenneyPlaystationView,
                                                    .plus = button_glyphs::kKenneyPlaystationMenu,
                                                    .cross = button_glyphs::kKenneyPlaystationDpad,
                                                    .cross_left = button_glyphs::kKenneyPlaystationDpadLeft,
                                                    .cross_right = button_glyphs::kKenneyPlaystationDpadRight,
                                                    .cross_up = button_glyphs::kKenneyPlaystationDpadUp,
                                                    .cross_down = button_glyphs::kKenneyPlaystationDpadDown,
                                                    .cross_sideways = button_glyphs::kKenneyPlaystationDpadHorizontal,
                                                    .cross_upright = button_glyphs::kKenneyPlaystationDpadVertical,
                                                    .controller = button_glyphs::kPlaystationController};

/// Null for a look without a controller of this kind: the game's own pictures, or keys.
[[nodiscard]] constexpr const PadGlyphs *pad_glyphs(ShownButtons shown) {
  const bool is_outlined = shown.art == ButtonArt::Outlined;
  switch (shown.look) {
  case ButtonLook::Xbox:
    return is_outlined ? &kXboxGlyphs : &kKenneyXboxGlyphs;
  case ButtonLook::PlayStation:
    return is_outlined ? &kPlayStationGlyphs : &kKenneyPlayStationGlyphs;
  default:
    return nullptr;
  }
}

} // namespace sparks::snowdrop
