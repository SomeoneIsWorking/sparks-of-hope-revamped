#include "snowdrop/key_pictures.h"

#include "button_glyphs.h"

#include <algorithm>
#include <array>

namespace sparks::snowdrop {

namespace {

namespace glyphs = button_glyphs;
namespace input = switchport::input;

/// The sizes a key is drawn in: alone, one of two, one of four.
inline constexpr std::uint32_t kWhole = 128;
inline constexpr std::uint32_t kHalf = 64;
inline constexpr std::uint32_t kThird = 42;

struct KeyPicture {
  SDL_Scancode key;
  ButtonSheet::Glyph whole;
  ButtonSheet::Glyph half;
  ButtonSheet::Glyph third;
};
constexpr std::array kPictures{
    KeyPicture{SDL_SCANCODE_RETURN, glyphs::kKeyEnter, glyphs::kKeyEnterHalf, glyphs::kKeyEnterThird},
    KeyPicture{SDL_SCANCODE_ESCAPE, glyphs::kKeyEsc, glyphs::kKeyEscHalf, glyphs::kKeyEscThird},
    KeyPicture{SDL_SCANCODE_LSHIFT, glyphs::kKeyShift, glyphs::kKeyShiftHalf, glyphs::kKeyShiftThird},
    KeyPicture{SDL_SCANCODE_LCTRL, glyphs::kKeyCtrl, glyphs::kKeyCtrlHalf, glyphs::kKeyCtrlThird},
    KeyPicture{SDL_SCANCODE_TAB, glyphs::kKeyTab, glyphs::kKeyTabHalf, glyphs::kKeyTabThird},
    KeyPicture{SDL_SCANCODE_LEFT, glyphs::kArrowLeft, glyphs::kArrowLeftHalf, glyphs::kArrowLeftThird},
    KeyPicture{SDL_SCANCODE_RIGHT, glyphs::kArrowRight, glyphs::kArrowRightHalf, glyphs::kArrowRightThird},
    KeyPicture{SDL_SCANCODE_UP, glyphs::kArrowUp, glyphs::kArrowUpHalf, glyphs::kArrowUpThird},
    KeyPicture{SDL_SCANCODE_DOWN, glyphs::kArrowDown, glyphs::kArrowDownHalf, glyphs::kArrowDownThird},
    KeyPicture{SDL_SCANCODE_A, glyphs::kKeyA, glyphs::kKeyAHalf, glyphs::kKeyAThird},
    KeyPicture{SDL_SCANCODE_C, glyphs::kKeyC, glyphs::kKeyCHalf, glyphs::kKeyCThird},
    KeyPicture{SDL_SCANCODE_D, glyphs::kKeyD, glyphs::kKeyDHalf, glyphs::kKeyDThird},
    KeyPicture{SDL_SCANCODE_E, glyphs::kKeyE, glyphs::kKeyEHalf, glyphs::kKeyEThird},
    KeyPicture{SDL_SCANCODE_F, glyphs::kKeyF, glyphs::kKeyFHalf, glyphs::kKeyFThird},
    KeyPicture{SDL_SCANCODE_I, glyphs::kKeyI, glyphs::kKeyIHalf, glyphs::kKeyIThird},
    KeyPicture{SDL_SCANCODE_J, glyphs::kKeyJ, glyphs::kKeyJHalf, glyphs::kKeyJThird},
    KeyPicture{SDL_SCANCODE_K, glyphs::kKeyK, glyphs::kKeyKHalf, glyphs::kKeyKThird},
    KeyPicture{SDL_SCANCODE_L, glyphs::kKeyL, glyphs::kKeyLHalf, glyphs::kKeyLThird},
    KeyPicture{SDL_SCANCODE_M, glyphs::kKeyM, glyphs::kKeyMHalf, glyphs::kKeyMThird},
    KeyPicture{SDL_SCANCODE_Q, glyphs::kKeyQ, glyphs::kKeyQHalf, glyphs::kKeyQThird},
    KeyPicture{SDL_SCANCODE_R, glyphs::kKeyR, glyphs::kKeyRHalf, glyphs::kKeyRThird},
    KeyPicture{SDL_SCANCODE_S, glyphs::kKeyS, glyphs::kKeySHalf, glyphs::kKeySThird},
    KeyPicture{SDL_SCANCODE_V, glyphs::kKeyV, glyphs::kKeyVHalf, glyphs::kKeyVThird},
    KeyPicture{SDL_SCANCODE_W, glyphs::kKeyW, glyphs::kKeyWHalf, glyphs::kKeyWThird},
};

constexpr bool is_drawn(SDL_Scancode key) {
  return std::ranges::find(kPictures, key, &KeyPicture::key) != kPictures.end();
}
constexpr bool are_drawn(const DirectionKeys &keys) {
  return is_drawn(keys.left) && is_drawn(keys.right) && is_drawn(keys.up) && is_drawn(keys.down);
}
static_assert(std::ranges::all_of(input::kKeys,
                                  [](const input::KeyMapping &mapping) {
                                    return is_drawn(input::key_of(mapping.to));
                                  }),
              "tools/draw_buttons.py has to draw every key that a prompt shows");
static_assert(are_drawn(input::kLeftStickKeys) && are_drawn(input::kRightStickKeys));

void draw_key(ButtonSheet &sheet, const Place &place, SDL_Scancode key) {
  const KeyPicture &picture = *std::ranges::find(kPictures, key, &KeyPicture::key);
  sheet.draw(place, place.size == kWhole ? picture.whole : place.size == kHalf ? picture.half : picture.third);
}

} // namespace

void draw_keys(ButtonSheet &sheet, const Place &place, const DirectionKeys &keys) {
  const auto put = [&](std::uint32_t right, std::uint32_t down, std::uint32_t size, SDL_Scancode key) {
    draw_key(sheet, {.x = place.x + right, .y = place.y + down, .size = size}, key);
  };
  sheet.clear(place);
  const bool across = keys.right != SDL_SCANCODE_UNKNOWN;
  const bool upright = keys.up != SDL_SCANCODE_UNKNOWN;
  if (across && upright) {
    put(43, 22, kThird, keys.up);
    put(1, 64, kThird, keys.left);
    put(43, 64, kThird, keys.down);
    put(85, 64, kThird, keys.right);
  } else if (across) {
    put(0, 32, kHalf, keys.left);
    put(kHalf, 32, kHalf, keys.right);
  } else if (upright) {
    put(32, 0, kHalf, keys.up);
    put(32, kHalf, kHalf, keys.down);
  } else {
    put(0, 0, kWhole, keys.left);
  }
}

} // namespace sparks::snowdrop
