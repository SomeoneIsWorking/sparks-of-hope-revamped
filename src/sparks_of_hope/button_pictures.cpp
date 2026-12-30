#include "button_pictures.h"

#include "button_glyphs.h"
#include "snowdrop/key_pictures.h"
#include "snowdrop/pad_glyphs.h"

#include <array>

namespace sparks::sparks_of_hope {

namespace {

namespace glyphs = button_glyphs;
namespace input = switchport::input;
using snowdrop::ButtonSheet;
using snowdrop::kCrossKeys;
using snowdrop::key_for;
using snowdrop::one_key;
using snowdrop::pad_glyphs;
using snowdrop::PadButton;
using snowdrop::PadGlyphs;
using snowdrop::Place;
using snowdrop::ShownButtons;
using snowdrop::sideways;
using snowdrop::upright;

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
/// What controllers of other makes draw each in their own way. A and B are apart, they can change places.
struct PadReplacement {
  Place place;
  PadButton button;
};
constexpr std::array kPads{
    PadReplacement{.place = button(2, 0), .button = &PadGlyphs::left_trigger},
    PadReplacement{.place = button(3, 0), .button = &PadGlyphs::right_trigger},
    PadReplacement{.place = button(4, 0), .button = &PadGlyphs::left_shoulder},
    PadReplacement{.place = button(5, 0), .button = &PadGlyphs::right_shoulder},
    PadReplacement{.place = button(0, 1), .button = &PadGlyphs::minus},
    PadReplacement{.place = button(1, 1), .button = &PadGlyphs::plus},
    PadReplacement{.place = button(6, 1), .button = &PadGlyphs::top},
    PadReplacement{.place = button(7, 1), .button = &PadGlyphs::left},
};
/// The Joy-Con's four direction buttons are a cross on every other controller, the same on all.
constexpr std::array kCross{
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

struct KeyReplacement {
  Place place;
  snowdrop::DirectionKeys keys;
};
constexpr std::array kKeyboard{
    KeyReplacement{button(0, 0), key_for(input::kStickL)},
    KeyReplacement{button(1, 0), key_for(input::kStickR)},
    KeyReplacement{button(2, 0), key_for(input::kZL)},
    KeyReplacement{button(3, 0), key_for(input::kZR)},
    KeyReplacement{button(4, 0), key_for(input::kL)},
    KeyReplacement{button(5, 0), key_for(input::kR)},
    KeyReplacement{kA, key_for(input::kA)},
    KeyReplacement{kB, key_for(input::kB)},
    KeyReplacement{button(0, 1), key_for(input::kMinus)},
    KeyReplacement{button(1, 1), key_for(input::kPlus)},
    KeyReplacement{button(2, 1), key_for(input::kMinus)},
    KeyReplacement{button(3, 1), key_for(input::kPlus)},
    KeyReplacement{button(4, 1), key_for(input::kMinus)},
    KeyReplacement{button(5, 1), key_for(input::kPlus)},
    KeyReplacement{button(6, 1), key_for(input::kX)},
    KeyReplacement{button(7, 1), key_for(input::kY)},
    KeyReplacement{button(4, 2), key_for(input::kLeft)},
    KeyReplacement{button(5, 2), key_for(input::kRight)},
    KeyReplacement{button(6, 2), key_for(input::kUp)},
    KeyReplacement{button(7, 2), key_for(input::kDown)},
    // The cross of a Pro Controller.
    KeyReplacement{button(0, 3), key_for(input::kLeft)},
    KeyReplacement{button(1, 3), key_for(input::kRight)},
    KeyReplacement{button(2, 3), key_for(input::kUp)},
    KeyReplacement{button(3, 3), key_for(input::kDown)},
    KeyReplacement{button(4, 3), sideways(kCrossKeys)},
    KeyReplacement{button(5, 3), upright(kCrossKeys)},
    KeyReplacement{button(6, 3), kCrossKeys},
    KeyReplacement{button(7, 3), kCrossKeys},
    // The four direction buttons of a Joy-Con, with arrows and as dots.
    KeyReplacement{button(0, 4), key_for(input::kLeft)},
    KeyReplacement{button(1, 4), key_for(input::kRight)},
    KeyReplacement{button(2, 4), key_for(input::kUp)},
    KeyReplacement{button(3, 4), key_for(input::kDown)},
    KeyReplacement{button(4, 4), sideways(kCrossKeys)},
    KeyReplacement{button(5, 4), upright(kCrossKeys)},
    KeyReplacement{button(6, 4), kCrossKeys},
    KeyReplacement{button(7, 4), kCrossKeys},
    KeyReplacement{button(0, 5), key_for(input::kLeft)},
    KeyReplacement{button(1, 5), key_for(input::kRight)},
    KeyReplacement{button(2, 5), key_for(input::kUp)},
    KeyReplacement{button(3, 5), key_for(input::kDown)},
    KeyReplacement{button(4, 5), sideways(kCrossKeys)},
    KeyReplacement{button(5, 5), upright(kCrossKeys)},
    KeyReplacement{button(6, 5), kCrossKeys},
    // The sticks, moved.
    KeyReplacement{button(7, 5), one_key(input::kLeftStickKeys.left)},
    KeyReplacement{button(0, 6), one_key(input::kLeftStickKeys.right)},
    KeyReplacement{button(1, 6), one_key(input::kLeftStickKeys.up)},
    KeyReplacement{button(2, 6), one_key(input::kLeftStickKeys.down)},
    KeyReplacement{button(3, 6), upright(input::kLeftStickKeys)},
    KeyReplacement{button(4, 6), sideways(input::kLeftStickKeys)},
    KeyReplacement{button(5, 6), input::kLeftStickKeys},
    KeyReplacement{button(6, 6), input::kLeftStickKeys},
    KeyReplacement{button(7, 6), one_key(input::kRightStickKeys.left)},
    KeyReplacement{button(0, 7), one_key(input::kRightStickKeys.right)},
    KeyReplacement{button(1, 7), one_key(input::kRightStickKeys.up)},
    KeyReplacement{button(2, 7), one_key(input::kRightStickKeys.down)},
    KeyReplacement{button(3, 7), upright(input::kRightStickKeys)},
    KeyReplacement{button(4, 7), sideways(input::kRightStickKeys)},
    KeyReplacement{button(5, 7), input::kRightStickKeys},
    KeyReplacement{button(6, 7), input::kRightStickKeys},
};

void redraw_buttons(ButtonSheet &sheet, ShownButtons shown) {
  if (shown.look == ButtonLook::Keyboard) {
    for (const KeyReplacement &replacement : kKeyboard) {
      snowdrop::draw_keys(sheet, replacement.place, replacement.keys);
    }
    return;
  }
  if (const PadGlyphs *pad = pad_glyphs(shown.look)) {
    for (const PadReplacement &replacement : kPads) {
      sheet.draw(replacement.place, pad->*replacement.button);
    }
    for (const Replacement &replacement : kCross) {
      sheet.draw(replacement.place, replacement.glyph);
    }
    sheet.draw(kA, pad->right);
    sheet.draw(kB, pad->bottom);
  }
  if (shown.bottom_is_a) {
    sheet.swap(kA, kB);
  }
}

void redraw_sections(ButtonSheet &sheet, ShownButtons shown) {
  if (shown.look == ButtonLook::Keyboard) {
    sheet.draw(kControls, glyphs::kKeyboard);
  } else if (const PadGlyphs *pad = pad_glyphs(shown.look)) {
    sheet.draw(kControls, glyphs::kGamepadFlat);
    sheet.draw(kControlsChosen, pad->controller);
  }
}

} // namespace

std::vector<snowdrop::ButtonPicture> button_pictures() {
  return {{.block = kBlock, .size = kButtonsWidth, .content = kButtonsContent, .redraw = redraw_buttons},
          {.block = kBlock, .size = kSectionsWidth, .content = kSectionsContent, .redraw = redraw_sections}};
}

} // namespace sparks::sparks_of_hope
