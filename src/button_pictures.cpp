#include "button_pictures.h"

#include "button_glyphs.h"

#include <algorithm>
#include <array>
#include <utility>
#include <vector>

namespace sparks {

namespace {

namespace glyphs = button_glyphs;

/// The game's sheet of buttons: eight by eight cells.
inline constexpr std::uint32_t kSheetSize = 1024;
inline constexpr std::uint64_t kSheetContent = 0x6060AFFD11E9D53E;
inline constexpr std::uint32_t kAcross = 8;
inline constexpr std::size_t kTexelBytes = 4;

struct Cell {
  std::uint32_t column;
  std::uint32_t row;
};
inline constexpr Cell kA{.column = 6, .row = 0};
inline constexpr Cell kB{.column = 7, .row = 0};

struct Replacement {
  Cell cell;
  const glyphs::Mask *glyph;
};
/// The Joy-Con's four direction buttons are a cross on every other controller. A and B are apart, they can change
/// places.
const std::array kXbox{
    Replacement{.cell = {.column = 2, .row = 0}, .glyph = &glyphs::kLt},
    Replacement{.cell = {.column = 3, .row = 0}, .glyph = &glyphs::kRt},
    Replacement{.cell = {.column = 4, .row = 0}, .glyph = &glyphs::kLb},
    Replacement{.cell = {.column = 5, .row = 0}, .glyph = &glyphs::kRb},
    Replacement{.cell = {.column = 0, .row = 1}, .glyph = &glyphs::kView},
    Replacement{.cell = {.column = 1, .row = 1}, .glyph = &glyphs::kMenu},
    Replacement{.cell = {.column = 6, .row = 1}, .glyph = &glyphs::kFaceY},
    Replacement{.cell = {.column = 7, .row = 1}, .glyph = &glyphs::kFaceX},
    Replacement{.cell = {.column = 4, .row = 2}, .glyph = &glyphs::kDpadLeft},
    Replacement{.cell = {.column = 5, .row = 2}, .glyph = &glyphs::kDpadRight},
    Replacement{.cell = {.column = 6, .row = 2}, .glyph = &glyphs::kDpadUp},
    Replacement{.cell = {.column = 7, .row = 2}, .glyph = &glyphs::kDpadDown},
    Replacement{.cell = {.column = 0, .row = 4}, .glyph = &glyphs::kDpadLeft},
    Replacement{.cell = {.column = 1, .row = 4}, .glyph = &glyphs::kDpadRight},
    Replacement{.cell = {.column = 2, .row = 4}, .glyph = &glyphs::kDpadUp},
    Replacement{.cell = {.column = 3, .row = 4}, .glyph = &glyphs::kDpadDown},
    Replacement{.cell = {.column = 4, .row = 4}, .glyph = &glyphs::kDpadHorizontal},
    Replacement{.cell = {.column = 5, .row = 4}, .glyph = &glyphs::kDpadVertical},
    Replacement{.cell = {.column = 6, .row = 4}, .glyph = &glyphs::kDpadAll},
    Replacement{.cell = {.column = 7, .row = 4}, .glyph = &glyphs::kDpad},
};

/// One level of the sheet, whose cells get smaller with it.
class Sheet {
public:
  Sheet(std::span<std::uint8_t> texels, std::uint32_t width) : texels_(texels), width_(width), cell_(width / kAcross) {}

  void draw(const Cell &cell, const glyphs::Mask &glyph) {
    const std::size_t step = glyphs::kSize / cell_;
    for (std::size_t y = 0; y < cell_; ++y) {
      for (std::size_t x = 0; x < cell_; ++x) {
        std::size_t covered = 0;
        for (std::size_t row = y * step; row < (y + 1) * step; ++row) {
          for (std::size_t column = x * step; column < (x + 1) * step; ++column) {
            covered += glyph.at(row * glyphs::kSize + column);
          }
        }
        const std::span<std::uint8_t> texel = texels_.subspan(at(cell, x, y), kTexelBytes);
        std::ranges::fill(texel, std::uint8_t{0xFF});
        texel[3] = static_cast<std::uint8_t>(covered / (step * step));
      }
    }
  }

  void swap(const Cell &left, const Cell &right) {
    for (std::size_t y = 0; y < cell_; ++y) {
      std::ranges::swap_ranges(texels_.subspan(at(left, 0, y), cell_ * kTexelBytes),
                               texels_.subspan(at(right, 0, y), cell_ * kTexelBytes));
    }
  }

private:
  [[nodiscard]] std::size_t at(const Cell &cell, std::size_t x, std::size_t y) const {
    return ((cell.row * cell_ + y) * width_ + cell.column * cell_ + x) * kTexelBytes;
  }

  std::span<std::uint8_t> texels_;
  std::size_t width_;
  std::size_t cell_;
};

} // namespace

ButtonPictures::ButtonPictures(switchport::Game &game) : pictures_(game.graphics().redrawn()) {
  pictures_.add({.block_width = 5,
                 .block_height = 5,
                 .width = kSheetSize,
                 .height = kSheetSize,
                 .content = kSheetContent,
                 .redraw = [this](std::span<std::uint8_t> texels, std::uint32_t width, std::uint32_t /*height*/) {
                   redraw(texels, width);
                 }});
}

void ButtonPictures::show(bool xbox, bool bottom_is_a) {
  const Shown shown{.xbox = xbox, .bottom_is_a = bottom_is_a};
  if (shown_.exchange(shown) != shown) {
    pictures_.redraw();
  }
}

void ButtonPictures::redraw(std::span<std::uint8_t> texels, std::uint32_t width) const {
  const Shown shown = shown_;
  Sheet sheet(texels, width);
  if (shown.xbox) {
    for (const Replacement &replacement : kXbox) {
      sheet.draw(replacement.cell, *replacement.glyph);
    }
    sheet.draw(kA, glyphs::kFaceB);
    sheet.draw(kB, glyphs::kFaceA);
  }
  if (shown.bottom_is_a) {
    sheet.swap(kA, kB);
  }
}

} // namespace sparks
