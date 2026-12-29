#include "snowdrop/button_sheet.h"

#include <algorithm>

namespace sparks::snowdrop {

namespace {

inline constexpr std::size_t kTexelBytes = 4;
inline constexpr std::size_t kColours = 3;
inline constexpr std::uint32_t kOpaque = 255;

/// Where a round button shows its rim and its ground, in parts of its size from the top on its middle line.
inline constexpr std::uint32_t kParts = 128;
inline constexpr std::uint32_t kRim = 3;
inline constexpr std::uint32_t kGround = 112;
/// How far from the middle the ground reaches at least.
inline constexpr std::uint32_t kGroundRadius = 48;

/// The greys of a muted button lie between these.
inline constexpr std::uint32_t kDarkest = 0x50;
inline constexpr std::uint32_t kGreys = 0x80;

} // namespace

std::size_t ButtonSheet::at(std::uint32_t x, std::uint32_t y) const {
  return (std::size_t{y} * width_ + x) * kTexelBytes;
}

template <typename Do> void ButtonSheet::for_each(const Place &place, Do &&action) {
  for (std::uint32_t y = place.y / step_; y * step_ < place.y + place.size; ++y) {
    for (std::uint32_t x = place.x / step_; x * step_ < place.x + place.size; ++x) {
      action(x, y);
    }
  }
}

void ButtonSheet::draw(const Place &place, Glyph glyph) {
  for_each(place, [&](std::uint32_t x, std::uint32_t y) {
    blend(at(x, y), covered(place, glyph, x, y));
  });
}

void ButtonSheet::clear(const Place &place) {
  for_each(place, [&](std::uint32_t x, std::uint32_t y) {
    std::ranges::fill(texels_.subspan(at(x, y), kTexelBytes), std::uint8_t{0});
  });
}

void ButtonSheet::swap(const Place &left, const Place &right) {
  for (std::uint32_t y = 0; y < left.size / step_; ++y) {
    const std::size_t bytes = left.size / step_ * kTexelBytes;
    std::ranges::swap_ranges(texels_.subspan(at(left.x / step_, left.y / step_ + y), bytes),
                             texels_.subspan(at(right.x / step_, right.y / step_ + y), bytes));
  }
}

void ButtonSheet::mute(const Place &place) {
  for_each(place, [&](std::uint32_t x, std::uint32_t y) {
    const auto colour = texels_.subspan(at(x, y), kColours);
    const std::uint32_t light = (colour[0] * 2U + colour[1] * 5U + colour[2]) / 8U;
    std::ranges::fill(colour, static_cast<std::uint8_t>(kDarkest + light * kGreys / kOpaque));
  });
}

void ButtonSheet::letter(const Place &place, Glyph cut) {
  const auto colour_at = [&](std::uint32_t part) {
    std::array<std::uint32_t, kColours> colour{};
    const std::size_t from = at((place.x + place.size / 2) / step_, (place.y + part * place.size / kParts) / step_);
    std::ranges::copy(texels_.subspan(from, kColours), colour.begin());
    return colour;
  };
  const auto rim = colour_at(kRim);
  const auto ground = colour_at(kGround);
  const auto middle = static_cast<std::int64_t>(place.size / 2);
  const auto radius = static_cast<std::int64_t>(kGroundRadius * place.size / kParts);
  for_each(place, [&](std::uint32_t x, std::uint32_t y) {
    const std::int64_t right = std::int64_t{x} * step_ + step_ / 2 - place.x - middle;
    const std::int64_t down = std::int64_t{y} * step_ + step_ / 2 - place.y - middle;
    const Share disc = covered(place, cut, x, y);
    if (right * right + down * down > radius * radius || disc.pixels == 0) {
      return;
    }
    const std::uint32_t whole = disc.pixels * kOpaque;
    const auto colour = texels_.subspan(at(x, y), kColours);
    for (std::size_t channel = 0; channel < kColours; ++channel) {
      colour[channel] =
          static_cast<std::uint8_t>((ground.at(channel) * disc.alpha + rim.at(channel) * (whole - disc.alpha)) / whole);
    }
  });
}

ButtonSheet::Share ButtonSheet::covered(const Place &place,
                                        Glyph glyph,
                                        // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): a texel
                                        std::uint32_t x,
                                        std::uint32_t y) const {
  Share share;
  for (std::uint32_t row = std::max(y * step_, place.y); row < std::min((y + 1) * step_, place.y + place.size); ++row) {
    for (std::uint32_t column = std::max(x * step_, place.x); column < std::min((x + 1) * step_, place.x + place.size);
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

void ButtonSheet::blend(std::size_t texel, Share share) {
  const std::uint32_t whole = step_ * step_;
  const std::uint32_t kept = (whole - share.pixels) * texels_[texel + kColours];
  share.alpha += kept;
  for (std::size_t channel = 0; channel < share.colour.size(); ++channel) {
    std::uint8_t &value = texels_[texel + channel];
    const std::uint32_t sum = share.colour.at(channel) + value * kept;
    value = static_cast<std::uint8_t>(share.alpha == 0 ? 0 : sum / share.alpha);
  }
  texels_[texel + kColours] = static_cast<std::uint8_t>(share.alpha / whole);
}

} // namespace sparks::snowdrop
