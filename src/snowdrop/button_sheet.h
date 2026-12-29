#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

namespace sparks::snowdrop {

/// A square of a sheet, in texels of its largest level.
struct Place {
  std::uint32_t x;
  std::uint32_t y;
  std::uint32_t size;
};

/// One level of a sheet of buttons, which is smaller than the largest by a power of two. See docs/button-pictures.md.
class ButtonSheet {
public:
  /// A picture of a place's size, with red in the lowest byte and alpha in the highest.
  using Glyph = std::span<const std::uint32_t>;

  ButtonSheet(std::span<std::uint8_t> texels, std::uint32_t width, std::uint32_t largest)
      : texels_(texels), width_(width), step_(largest / width) {}

  /// Puts a glyph there. A texel on the place's edge keeps what the glyph does not reach.
  void draw(const Place &place, Glyph glyph);
  /// Leaves nothing there.
  void clear(const Place &place);
  void swap(const Place &left, const Place &right);
  /// Takes the colours out, as for a button that does nothing now.
  void mute(const Place &place);
  /// Puts another letter on a round button in the button's own two colours. The letter is what `cut`, a disc, leaves
  /// out.
  void letter(const Place &place, Glyph cut);

private:
  /// The glyph's share of a texel: colours times their alpha, alpha, and how many of its pixels fall there.
  struct Share {
    std::array<std::uint32_t, 3> colour{};
    std::uint32_t alpha = 0;
    std::uint32_t pixels = 0;
  };

  [[nodiscard]] std::size_t at(std::uint32_t x, std::uint32_t y) const;
  [[nodiscard]] Share covered(const Place &place, Glyph glyph, std::uint32_t x, std::uint32_t y) const;
  void blend(std::size_t texel, Share share);
  template <typename Do> void for_each(const Place &place, Do &&action);

  std::span<std::uint8_t> texels_;
  std::uint32_t width_;
  std::uint32_t step_;
};

} // namespace sparks::snowdrop
