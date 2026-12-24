#include "button_pictures.h"

#include "button_glyphs.h"

#include <array>

namespace sparks::sparks_of_hope {

namespace {

namespace glyphs = button_glyphs;
using snowdrop::ButtonSheet;
using snowdrop::Place;
using snowdrop::ShownButtons;

/// The size of the blocks of both sheets.
inline constexpr std::uint32_t kBlock = 5;

/// The game's sheet of buttons: eight by eight cells.
inline constexpr std::uint32_t kButtonsWidth = 1024;
inline constexpr std::uint64_t kButtonsContent = 0x6060AFFD11E9D53E;
constexpr Place button(std::uint32_t column, std::uint32_t row) {
  return {.x = column * 128, .y = row * 128, .size = 128};
}
inline constexpr Place kA = button(6, 0);
inline constexpr Place kB = button(7, 0);

/// The game's sheet of icons for the sections of its settings.
inline constexpr std::uint32_t kSectionsWidth = 512;
inline constexpr std::uint64_t kSectionsContent = 0x28C97E71C72EA285;
inline constexpr Place kControls{.x = 200, .y = 0, .size = 100};
inline constexpr Place kControlsChosen{.x = 300, .y = 0, .size = 100};

struct Replacement {
  Place place;
  ButtonSheet::Glyph glyph;
};
/// The Joy-Con's four direction buttons are a cross on every other controller. A and B are apart, they can change
/// places.
constexpr std::array kXbox{
    Replacement{.place = button(2, 0), .glyph = glyphs::kLt},
    Replacement{.place = button(3, 0), .glyph = glyphs::kRt},
    Replacement{.place = button(4, 0), .glyph = glyphs::kLb},
    Replacement{.place = button(5, 0), .glyph = glyphs::kRb},
    Replacement{.place = button(0, 1), .glyph = glyphs::kView},
    Replacement{.place = button(1, 1), .glyph = glyphs::kMenu},
    Replacement{.place = button(6, 1), .glyph = glyphs::kFaceY},
    Replacement{.place = button(7, 1), .glyph = glyphs::kFaceX},
    Replacement{.place = button(4, 2), .glyph = glyphs::kDpadLeft},
    Replacement{.place = button(5, 2), .glyph = glyphs::kDpadRight},
    Replacement{.place = button(6, 2), .glyph = glyphs::kDpadUp},
    Replacement{.place = button(7, 2), .glyph = glyphs::kDpadDown},
    Replacement{.place = button(0, 4), .glyph = glyphs::kDpadLeft},
    Replacement{.place = button(1, 4), .glyph = glyphs::kDpadRight},
    Replacement{.place = button(2, 4), .glyph = glyphs::kDpadUp},
    Replacement{.place = button(3, 4), .glyph = glyphs::kDpadDown},
    Replacement{.place = button(4, 4), .glyph = glyphs::kDpadHorizontal},
    Replacement{.place = button(5, 4), .glyph = glyphs::kDpadVertical},
    Replacement{.place = button(6, 4), .glyph = glyphs::kDpad},
    Replacement{.place = button(7, 4), .glyph = glyphs::kDpad},
};

void redraw_buttons(ButtonSheet &sheet, ShownButtons shown) {
  if (shown.xbox) {
    for (const Replacement &replacement : kXbox) {
      sheet.draw(replacement.place, replacement.glyph);
    }
    sheet.draw(kA, glyphs::kFaceB);
    sheet.draw(kB, glyphs::kFaceA);
  }
  if (shown.bottom_is_a) {
    sheet.swap(kA, kB);
  }
}

void redraw_sections(ButtonSheet &sheet, ShownButtons shown) {
  if (shown.xbox) {
    sheet.draw(kControls, glyphs::kGamepadFlat);
    sheet.draw(kControlsChosen, glyphs::kGamepadPicture);
  }
}

} // namespace

std::vector<snowdrop::ButtonPicture> button_pictures() {
  return {{.block = kBlock, .size = kButtonsWidth, .content = kButtonsContent, .redraw = redraw_buttons},
          {.block = kBlock, .size = kSectionsWidth, .content = kSectionsContent, .redraw = redraw_sections}};
}

} // namespace sparks::sparks_of_hope
