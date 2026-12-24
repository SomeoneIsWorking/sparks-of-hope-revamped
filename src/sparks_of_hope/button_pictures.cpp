#include "button_pictures.h"

#include "button_glyphs.h"

#include <algorithm>
#include <array>
#include <utility>
#include <vector>

namespace sparks::sparks_of_hope {

namespace {

namespace glyphs = button_glyphs;

inline constexpr std::size_t kTexelBytes = 4;

/// A square of a sheet, in texels of its largest level.
struct Place {
  std::uint32_t x;
  std::uint32_t y;
  std::uint32_t size;
};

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
  std::span<const std::uint32_t> glyph;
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

/// One level of a sheet, which is smaller than the largest by a power of two.
class Sheet {
public:
  Sheet(std::span<std::uint8_t> texels, std::uint32_t width, std::uint32_t largest)
      : texels_(texels), width_(width), step_(largest / width) {}

  /// Puts a glyph of the place's size there. A texel on its edge keeps what the glyph does not reach.
  void draw(const Place &place, std::span<const std::uint32_t> glyph) {
    for (std::uint32_t y = place.y / step_; y * step_ < place.y + place.size; ++y) {
      for (std::uint32_t x = place.x / step_; x * step_ < place.x + place.size; ++x) {
        blend(at(x, y), covered(place, glyph, x, y));
      }
    }
  }

  void swap(const Place &left, const Place &right) {
    for (std::uint32_t y = 0; y < left.size / step_; ++y) {
      const std::size_t bytes = left.size / step_ * kTexelBytes;
      std::ranges::swap_ranges(texels_.subspan(at(left.x / step_, left.y / step_ + y), bytes),
                               texels_.subspan(at(right.x / step_, right.y / step_ + y), bytes));
    }
  }

private:
  /// The glyph's share of a texel: colours times their alpha, alpha, and how many of its pixels fall there.
  struct Share {
    std::array<std::uint32_t, 3> colour{};
    std::uint32_t alpha = 0;
    std::uint32_t pixels = 0;
  };

  [[nodiscard]] std::size_t at(std::uint32_t x, std::uint32_t y) const {
    return (std::size_t{y} * width_ + x) * kTexelBytes;
  }

  [[nodiscard]] Share covered(const Place &place,
                              std::span<const std::uint32_t> glyph,
                              // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): a texel
                              std::uint32_t x,
                              std::uint32_t y) const {
    Share share;
    for (std::uint32_t row = std::max(y * step_, place.y); row < std::min((y + 1) * step_, place.y + place.size);
         ++row) {
      for (std::uint32_t column = std::max(x * step_, place.x);
           column < std::min((x + 1) * step_, place.x + place.size);
           ++column) {
        const std::uint32_t pixel = glyph[std::size_t{row - place.y} * place.size + (column - place.x)];
        const std::uint32_t alpha = pixel >> 24U;
        for (std::size_t channel = 0; channel < share.colour.size(); ++channel) {
          share.colour.at(channel) += (pixel >> (8 * channel) & 0xFFU) * alpha;
        }
        share.alpha += alpha;
        ++share.pixels;
      }
    }
    return share;
  }

  void blend(std::size_t texel, Share share) {
    const std::uint32_t whole = step_ * step_;
    const std::uint32_t kept = (whole - share.pixels) * texels_[texel + 3];
    share.alpha += kept;
    for (std::size_t channel = 0; channel < share.colour.size(); ++channel) {
      std::uint8_t &value = texels_[texel + channel];
      const std::uint32_t sum = share.colour.at(channel) + value * kept;
      value = static_cast<std::uint8_t>(share.alpha == 0 ? 0 : sum / share.alpha);
    }
    texels_[texel + 3] = static_cast<std::uint8_t>(share.alpha / whole);
  }

  std::span<std::uint8_t> texels_;
  std::uint32_t width_;
  std::uint32_t step_;
};

} // namespace

ButtonPictures::ButtonPictures(switchport::Game &game) : pictures_(game.graphics().redrawn()) {
  add(kButtonsWidth, kButtonsContent, &ButtonPictures::redraw_buttons);
  add(kSectionsWidth, kSectionsContent, &ButtonPictures::redraw_sections);
}

void ButtonPictures::add(std::uint32_t size,
                         std::uint64_t content,
                         void (ButtonPictures::*redraw)(std::span<std::uint8_t>, std::uint32_t) const) {
  pictures_.add(
      {.block_width = 5,
       .block_height = 5,
       .width = size,
       .height = size,
       .content = content,
       .redraw = [this, redraw](std::span<std::uint8_t> texels, std::uint32_t width, std::uint32_t /*height*/) {
         (this->*redraw)(texels, width);
       }});
}

void ButtonPictures::show(bool xbox, bool bottom_is_a) {
  const Shown shown{.xbox = xbox, .bottom_is_a = bottom_is_a};
  if (shown_.exchange(shown) != shown) {
    pictures_.redraw();
  }
}

void ButtonPictures::redraw_buttons(std::span<std::uint8_t> texels, std::uint32_t width) const {
  const Shown shown = shown_;
  Sheet sheet(texels, width, kButtonsWidth);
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

void ButtonPictures::redraw_sections(std::span<std::uint8_t> texels, std::uint32_t width) const {
  if (shown_.load().xbox) {
    Sheet sheet(texels, width, kSectionsWidth);
    sheet.draw(kControls, glyphs::kGamepadFlat);
    sheet.draw(kControlsChosen, glyphs::kGamepadPicture);
  }
}

} // namespace sparks::sparks_of_hope
