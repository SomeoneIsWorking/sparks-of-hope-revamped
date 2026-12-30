#include "kingdom_battle/button_pictures.h"

#include "button_glyphs.h"
#include "snowdrop/key_pictures.h"
#include "snowdrop/pad_glyphs.h"

#include <array>
#include <cstdint>

namespace sparks::kingdom_battle {

namespace {

namespace glyphs = button_glyphs;
namespace input = switchport::input;
using snowdrop::ButtonSheet;
using snowdrop::DirectionKeys;
using snowdrop::key_for;
using snowdrop::pad_glyphs;
using snowdrop::PadButton;
using snowdrop::PadGlyphs;
using snowdrop::ShownButtons;

inline constexpr std::uint32_t kBlock = 4;
inline constexpr std::uint32_t kStickBlock = 5;
inline constexpr std::uint32_t kSize = 128;
inline constexpr snowdrop::Place kWhole{.x = 0, .y = 0, .size = kSize};

/// A button that other controllers name or draw in their own way, or a part of the cross; the muted picture is of one
/// that does nothing now.
struct Replacement {
  std::uint64_t content;
  PadButton pad = nullptr;
  /// Looks the same on all of them. For a button without `pad`.
  ButtonSheet::Glyph cross{};
  DirectionKeys keys;
  bool muted = false;
};
constexpr std::array kReplacements{
    Replacement{.content = 0x7DBE24F2C51A02BD, .pad = &PadGlyphs::left_shoulder, .keys = key_for(input::kL)},
    Replacement{
        .content = 0x8D46015ECC545BFB, .pad = &PadGlyphs::left_shoulder, .keys = key_for(input::kL), .muted = true},
    Replacement{.content = 0xE379937F84C89CBA, .pad = &PadGlyphs::right_shoulder, .keys = key_for(input::kR)},
    Replacement{
        .content = 0x37376904F4A8F023, .pad = &PadGlyphs::right_shoulder, .keys = key_for(input::kR), .muted = true},
    Replacement{.content = 0xAF0B72E257015EC9, .pad = &PadGlyphs::left_trigger, .keys = key_for(input::kZL)},
    Replacement{
        .content = 0x4BF1D227AEEE98D9, .pad = &PadGlyphs::left_trigger, .keys = key_for(input::kZL), .muted = true},
    Replacement{.content = 0x66CADA12BBC5927C, .pad = &PadGlyphs::right_trigger, .keys = key_for(input::kZR)},
    Replacement{
        .content = 0xE54E1318BD257975, .pad = &PadGlyphs::right_trigger, .keys = key_for(input::kZR), .muted = true},
    Replacement{.content = 0xDBC432C5CF7D96AD, .pad = &PadGlyphs::minus, .keys = key_for(input::kMinus)},
    Replacement{.content = 0x3F6B5FA9548923EB, .pad = &PadGlyphs::minus, .keys = key_for(input::kMinus), .muted = true},
    Replacement{.content = 0xBD1216088678EBE6, .pad = &PadGlyphs::plus, .keys = key_for(input::kPlus)},
    Replacement{.content = 0x96451C081AF69E7E, .pad = &PadGlyphs::plus, .keys = key_for(input::kPlus), .muted = true},
    Replacement{.content = 0x70C36B90F70EAA49, .pad = &PadGlyphs::top, .keys = key_for(input::kX)},
    Replacement{.content = 0xF9F7FAB620BD189E, .pad = &PadGlyphs::top, .keys = key_for(input::kX), .muted = true},
    Replacement{.content = 0xB8BBB4D05D53F9BA, .pad = &PadGlyphs::left, .keys = key_for(input::kY)},
    Replacement{.content = 0x798B6B83F77BE5B1, .pad = &PadGlyphs::left, .keys = key_for(input::kY), .muted = true},
    Replacement{.content = 0x83BE7E795B0EF787, .cross = glyphs::kDpadLeft, .keys = key_for(input::kLeft)},
    Replacement{
        .content = 0xD5CB8D762BC403F0, .cross = glyphs::kDpadLeft, .keys = key_for(input::kLeft), .muted = true},
    Replacement{.content = 0x503937EFA72B67F6, .cross = glyphs::kDpadRight, .keys = key_for(input::kRight)},
    Replacement{
        .content = 0x688D952D492A84AF, .cross = glyphs::kDpadRight, .keys = key_for(input::kRight), .muted = true},
    Replacement{.content = 0xCFE7E8E8E822AA08, .cross = glyphs::kDpadUp, .keys = key_for(input::kUp)},
    Replacement{.content = 0x49C54D4FC46BAF7A, .cross = glyphs::kDpadUp, .keys = key_for(input::kUp), .muted = true},
    Replacement{.content = 0x0F91E2AF950AC9DB, .cross = glyphs::kDpadDown, .keys = key_for(input::kDown)},
    Replacement{
        .content = 0xEA0E7BB792B34BD7, .cross = glyphs::kDpadDown, .keys = key_for(input::kDown), .muted = true},
    Replacement{.content = 0x7056BC62DC600627, .cross = glyphs::kDpadLeft, .keys = key_for(input::kLeft)},
    Replacement{.content = 0x173646B82FCF0613, .cross = glyphs::kDpadRight, .keys = key_for(input::kRight)},
    Replacement{.content = 0xD6BE3722826D7392,
                .cross = glyphs::kDpadHorizontal,
                .keys = snowdrop::sideways(snowdrop::kCrossKeys)},
};

/// The sticks, which look the same on every controller.
struct Stick {
  std::uint64_t content;
  DirectionKeys keys;
  bool muted;
};
constexpr std::array kSticks{
    Stick{.content = 0x00F528A4B3BF2C28, .keys = input::kLeftStickKeys, .muted = false},
    Stick{.content = 0xB0620D029EB0BFE7, .keys = input::kLeftStickKeys, .muted = true},
    Stick{.content = 0x305B4D3D893A2AF4, .keys = input::kRightStickKeys, .muted = false},
    Stick{.content = 0x7B43AFDF5F5A3684, .keys = input::kRightStickKeys, .muted = true},
};

/// The pictures of A and B, which can change places.
struct Confirm {
  std::uint64_t content;
  bool is_a;
  bool muted;
};
constexpr std::array kConfirm{
    Confirm{.content = 0xAA235F77BA6C9C7E, .is_a = true, .muted = false},
    Confirm{.content = 0x9FF6C522D2B38B7D, .is_a = true, .muted = true},
    Confirm{.content = 0xA8456256A6E4757E, .is_a = false, .muted = false},
    Confirm{.content = 0x9DB4EF068F1AD3E8, .is_a = false, .muted = true},
};

void draw(ButtonSheet &sheet, ButtonSheet::Glyph glyph, bool muted) {
  sheet.draw(kWhole, glyph);
  if (muted) {
    sheet.mute(kWhole);
  }
}

void draw(ButtonSheet &sheet, const DirectionKeys &keys, bool muted) {
  snowdrop::draw_keys(sheet, kWhole, keys);
  if (muted) {
    sheet.mute(kWhole);
  }
}

void redraw(ButtonSheet &sheet, ShownButtons shown, const Confirm &button) {
  if (shown.look == ButtonLook::Keyboard) {
    draw(sheet, key_for(button.is_a ? input::kA : input::kB), button.muted);
    return;
  }
  // A is at the bottom when the player chose so, and B otherwise.
  const bool at_bottom = button.is_a == shown.bottom_is_a;
  if (const PadGlyphs *pad = pad_glyphs(shown.look)) {
    draw(sheet, at_bottom ? pad->bottom : pad->right, button.muted);
  } else if (shown.bottom_is_a) {
    sheet.letter(kWhole, at_bottom ? glyphs::kCutFaceB : glyphs::kCutFaceA);
  }
}

} // namespace

std::vector<snowdrop::ButtonPicture> button_pictures() {
  std::vector<snowdrop::ButtonPicture> pictures;
  pictures.reserve(kReplacements.size() + kSticks.size() + kConfirm.size());
  for (const Replacement &button : kReplacements) {
    pictures.push_back({.block = kBlock,
                        .size = kSize,
                        .content = button.content,
                        .redraw = [&button](ButtonSheet &sheet, ShownButtons shown) {
                          if (shown.look == ButtonLook::Keyboard) {
                            draw(sheet, button.keys, button.muted);
                          } else if (const PadGlyphs *pad = pad_glyphs(shown.look)) {
                            draw(sheet, button.pad == nullptr ? button.cross : pad->*button.pad, button.muted);
                          }
                        }});
  }
  for (const Stick &stick : kSticks) {
    pictures.push_back({.block = kStickBlock,
                        .size = kSize,
                        .content = stick.content,
                        .redraw = [&stick](ButtonSheet &sheet, ShownButtons shown) {
                          if (shown.look == ButtonLook::Keyboard) {
                            draw(sheet, stick.keys, stick.muted);
                          }
                        }});
  }
  for (const Confirm &button : kConfirm) {
    pictures.push_back({.block = kBlock,
                        .size = kSize,
                        .content = button.content,
                        .redraw = [&button](ButtonSheet &sheet, ShownButtons shown) {
                          redraw(sheet, shown, button);
                        }});
  }
  return pictures;
}

} // namespace sparks::kingdom_battle
