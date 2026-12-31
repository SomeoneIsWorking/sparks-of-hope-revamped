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

struct KeySizes {
  ButtonSheet::Glyph whole;
  ButtonSheet::Glyph half;
  ButtonSheet::Glyph third;
};
struct KeyPicture {
  SDL_Scancode key;
  KeySizes outlined;
  KeySizes kenney;
};
constexpr std::array kPictures{
    KeyPicture{SDL_SCANCODE_RETURN,
               {glyphs::kKeyEnter, glyphs::kKeyEnterHalf, glyphs::kKeyEnterThird},
               {glyphs::kKenneyKeyEnter, glyphs::kKenneyKeyEnterHalf, glyphs::kKenneyKeyEnterThird}},
    KeyPicture{SDL_SCANCODE_ESCAPE,
               {glyphs::kKeyEsc, glyphs::kKeyEscHalf, glyphs::kKeyEscThird},
               {glyphs::kKenneyKeyEsc, glyphs::kKenneyKeyEscHalf, glyphs::kKenneyKeyEscThird}},
    KeyPicture{SDL_SCANCODE_LSHIFT,
               {glyphs::kKeyShift, glyphs::kKeyShiftHalf, glyphs::kKeyShiftThird},
               {glyphs::kKenneyKeyShift, glyphs::kKenneyKeyShiftHalf, glyphs::kKenneyKeyShiftThird}},
    KeyPicture{SDL_SCANCODE_LCTRL,
               {glyphs::kKeyCtrl, glyphs::kKeyCtrlHalf, glyphs::kKeyCtrlThird},
               {glyphs::kKenneyKeyCtrl, glyphs::kKenneyKeyCtrlHalf, glyphs::kKenneyKeyCtrlThird}},
    KeyPicture{SDL_SCANCODE_TAB,
               {glyphs::kKeyTab, glyphs::kKeyTabHalf, glyphs::kKeyTabThird},
               {glyphs::kKenneyKeyTab, glyphs::kKenneyKeyTabHalf, glyphs::kKenneyKeyTabThird}},
    KeyPicture{SDL_SCANCODE_LEFT,
               {glyphs::kArrowLeft, glyphs::kArrowLeftHalf, glyphs::kArrowLeftThird},
               {glyphs::kKenneyArrowLeft, glyphs::kKenneyArrowLeftHalf, glyphs::kKenneyArrowLeftThird}},
    KeyPicture{SDL_SCANCODE_RIGHT,
               {glyphs::kArrowRight, glyphs::kArrowRightHalf, glyphs::kArrowRightThird},
               {glyphs::kKenneyArrowRight, glyphs::kKenneyArrowRightHalf, glyphs::kKenneyArrowRightThird}},
    KeyPicture{SDL_SCANCODE_UP,
               {glyphs::kArrowUp, glyphs::kArrowUpHalf, glyphs::kArrowUpThird},
               {glyphs::kKenneyArrowUp, glyphs::kKenneyArrowUpHalf, glyphs::kKenneyArrowUpThird}},
    KeyPicture{SDL_SCANCODE_DOWN,
               {glyphs::kArrowDown, glyphs::kArrowDownHalf, glyphs::kArrowDownThird},
               {glyphs::kKenneyArrowDown, glyphs::kKenneyArrowDownHalf, glyphs::kKenneyArrowDownThird}},
    KeyPicture{SDL_SCANCODE_A,
               {glyphs::kKeyA, glyphs::kKeyAHalf, glyphs::kKeyAThird},
               {glyphs::kKenneyKeyA, glyphs::kKenneyKeyAHalf, glyphs::kKenneyKeyAThird}},
    KeyPicture{SDL_SCANCODE_C,
               {glyphs::kKeyC, glyphs::kKeyCHalf, glyphs::kKeyCThird},
               {glyphs::kKenneyKeyC, glyphs::kKenneyKeyCHalf, glyphs::kKenneyKeyCThird}},
    KeyPicture{SDL_SCANCODE_D,
               {glyphs::kKeyD, glyphs::kKeyDHalf, glyphs::kKeyDThird},
               {glyphs::kKenneyKeyD, glyphs::kKenneyKeyDHalf, glyphs::kKenneyKeyDThird}},
    KeyPicture{SDL_SCANCODE_E,
               {glyphs::kKeyE, glyphs::kKeyEHalf, glyphs::kKeyEThird},
               {glyphs::kKenneyKeyE, glyphs::kKenneyKeyEHalf, glyphs::kKenneyKeyEThird}},
    KeyPicture{SDL_SCANCODE_F,
               {glyphs::kKeyF, glyphs::kKeyFHalf, glyphs::kKeyFThird},
               {glyphs::kKenneyKeyF, glyphs::kKenneyKeyFHalf, glyphs::kKenneyKeyFThird}},
    KeyPicture{SDL_SCANCODE_I,
               {glyphs::kKeyI, glyphs::kKeyIHalf, glyphs::kKeyIThird},
               {glyphs::kKenneyKeyI, glyphs::kKenneyKeyIHalf, glyphs::kKenneyKeyIThird}},
    KeyPicture{SDL_SCANCODE_J,
               {glyphs::kKeyJ, glyphs::kKeyJHalf, glyphs::kKeyJThird},
               {glyphs::kKenneyKeyJ, glyphs::kKenneyKeyJHalf, glyphs::kKenneyKeyJThird}},
    KeyPicture{SDL_SCANCODE_K,
               {glyphs::kKeyK, glyphs::kKeyKHalf, glyphs::kKeyKThird},
               {glyphs::kKenneyKeyK, glyphs::kKenneyKeyKHalf, glyphs::kKenneyKeyKThird}},
    KeyPicture{SDL_SCANCODE_L,
               {glyphs::kKeyL, glyphs::kKeyLHalf, glyphs::kKeyLThird},
               {glyphs::kKenneyKeyL, glyphs::kKenneyKeyLHalf, glyphs::kKenneyKeyLThird}},
    KeyPicture{SDL_SCANCODE_M,
               {glyphs::kKeyM, glyphs::kKeyMHalf, glyphs::kKeyMThird},
               {glyphs::kKenneyKeyM, glyphs::kKenneyKeyMHalf, glyphs::kKenneyKeyMThird}},
    KeyPicture{SDL_SCANCODE_Q,
               {glyphs::kKeyQ, glyphs::kKeyQHalf, glyphs::kKeyQThird},
               {glyphs::kKenneyKeyQ, glyphs::kKenneyKeyQHalf, glyphs::kKenneyKeyQThird}},
    KeyPicture{SDL_SCANCODE_R,
               {glyphs::kKeyR, glyphs::kKeyRHalf, glyphs::kKeyRThird},
               {glyphs::kKenneyKeyR, glyphs::kKenneyKeyRHalf, glyphs::kKenneyKeyRThird}},
    KeyPicture{SDL_SCANCODE_S,
               {glyphs::kKeyS, glyphs::kKeySHalf, glyphs::kKeySThird},
               {glyphs::kKenneyKeyS, glyphs::kKenneyKeySHalf, glyphs::kKenneyKeySThird}},
    KeyPicture{SDL_SCANCODE_V,
               {glyphs::kKeyV, glyphs::kKeyVHalf, glyphs::kKeyVThird},
               {glyphs::kKenneyKeyV, glyphs::kKenneyKeyVHalf, glyphs::kKenneyKeyVThird}},
    KeyPicture{SDL_SCANCODE_W,
               {glyphs::kKeyW, glyphs::kKeyWHalf, glyphs::kKeyWThird},
               {glyphs::kKenneyKeyW, glyphs::kKenneyKeyWHalf, glyphs::kKenneyKeyWThird}},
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

void draw_key(ButtonSheet &sheet, const Place &place, SDL_Scancode key, ButtonArt art) {
  const KeyPicture &drawn = *std::ranges::find(kPictures, key, &KeyPicture::key);
  const KeySizes &picture = art == ButtonArt::Outlined ? drawn.outlined : drawn.kenney;
  sheet.draw(place, place.size == kWhole ? picture.whole : place.size == kHalf ? picture.half : picture.third);
}

} // namespace

void draw_keys(ButtonSheet &sheet, const Place &place, const DirectionKeys &keys, ButtonArt art) {
  const auto put = [&](std::uint32_t right, std::uint32_t down, std::uint32_t size, SDL_Scancode key) {
    draw_key(sheet, {.x = place.x + right, .y = place.y + down, .size = size}, key, art);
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
