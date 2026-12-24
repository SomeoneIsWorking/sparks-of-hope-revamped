#include "kingdom_battle/button_pictures.h"

#include "button_glyphs.h"

#include <array>
#include <cstdint>

namespace sparks::kingdom_battle {

namespace {

namespace glyphs = button_glyphs;
using snowdrop::ButtonSheet;
using snowdrop::ShownButtons;

inline constexpr std::uint32_t kBlock = 4;
inline constexpr std::uint32_t kSize = 128;
inline constexpr snowdrop::Place kWhole{.x = 0, .y = 0, .size = kSize};

/// A button that has another name or look on an Xbox controller; the muted picture is of one that does nothing now.
struct Xbox {
  std::uint64_t content;
  ButtonSheet::Glyph glyph;
  bool muted = false;
};
constexpr std::array kXbox{
    Xbox{.content = 0x7DBE24F2C51A02BD, .glyph = glyphs::kLb},
    Xbox{.content = 0x8D46015ECC545BFB, .glyph = glyphs::kLb, .muted = true},
    Xbox{.content = 0xE379937F84C89CBA, .glyph = glyphs::kRb},
    Xbox{.content = 0x37376904F4A8F023, .glyph = glyphs::kRb, .muted = true},
    Xbox{.content = 0xAF0B72E257015EC9, .glyph = glyphs::kLt},
    Xbox{.content = 0x4BF1D227AEEE98D9, .glyph = glyphs::kLt, .muted = true},
    Xbox{.content = 0x66CADA12BBC5927C, .glyph = glyphs::kRt},
    Xbox{.content = 0xE54E1318BD257975, .glyph = glyphs::kRt, .muted = true},
    Xbox{.content = 0xDBC432C5CF7D96AD, .glyph = glyphs::kView},
    Xbox{.content = 0x3F6B5FA9548923EB, .glyph = glyphs::kView, .muted = true},
    Xbox{.content = 0xBD1216088678EBE6, .glyph = glyphs::kMenu},
    Xbox{.content = 0x96451C081AF69E7E, .glyph = glyphs::kMenu, .muted = true},
    Xbox{.content = 0x70C36B90F70EAA49, .glyph = glyphs::kFaceY},
    Xbox{.content = 0xF9F7FAB620BD189E, .glyph = glyphs::kFaceY, .muted = true},
    Xbox{.content = 0xB8BBB4D05D53F9BA, .glyph = glyphs::kFaceX},
    Xbox{.content = 0x798B6B83F77BE5B1, .glyph = glyphs::kFaceX, .muted = true},
    Xbox{.content = 0x83BE7E795B0EF787, .glyph = glyphs::kDpadLeft},
    Xbox{.content = 0xD5CB8D762BC403F0, .glyph = glyphs::kDpadLeft, .muted = true},
    Xbox{.content = 0x503937EFA72B67F6, .glyph = glyphs::kDpadRight},
    Xbox{.content = 0x688D952D492A84AF, .glyph = glyphs::kDpadRight, .muted = true},
    Xbox{.content = 0xCFE7E8E8E822AA08, .glyph = glyphs::kDpadUp},
    Xbox{.content = 0x49C54D4FC46BAF7A, .glyph = glyphs::kDpadUp, .muted = true},
    Xbox{.content = 0x0F91E2AF950AC9DB, .glyph = glyphs::kDpadDown},
    Xbox{.content = 0xEA0E7BB792B34BD7, .glyph = glyphs::kDpadDown, .muted = true},
    Xbox{.content = 0x7056BC62DC600627, .glyph = glyphs::kDpadLeft},
    Xbox{.content = 0x173646B82FCF0613, .glyph = glyphs::kDpadRight},
    Xbox{.content = 0xD6BE3722826D7392, .glyph = glyphs::kDpadHorizontal},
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

void redraw(ButtonSheet &sheet, ShownButtons shown, const Confirm &button) {
  // An Xbox controller has its A at the bottom, a Switch one its B.
  const bool at_bottom = button.is_a == shown.bottom_is_a;
  if (shown.xbox) {
    draw(sheet, at_bottom ? glyphs::kFaceA : glyphs::kFaceB, button.muted);
  } else if (shown.bottom_is_a) {
    sheet.letter(kWhole, at_bottom ? glyphs::kCutFaceB : glyphs::kCutFaceA);
  }
}

} // namespace

std::vector<snowdrop::ButtonPicture> button_pictures() {
  std::vector<snowdrop::ButtonPicture> pictures;
  pictures.reserve(kXbox.size() + kConfirm.size());
  for (const Xbox &button : kXbox) {
    pictures.push_back({.block = kBlock,
                        .size = kSize,
                        .content = button.content,
                        .redraw = [&button](ButtonSheet &sheet, ShownButtons shown) {
                          if (shown.xbox) {
                            draw(sheet, button.glyph, button.muted);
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
