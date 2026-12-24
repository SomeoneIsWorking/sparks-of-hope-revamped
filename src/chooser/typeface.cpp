#include "chooser/typeface.h"

#include <ft2build.h>
#include FT_FREETYPE_H

#include <algorithm>
#include <stdexcept>
#include <string>

namespace sparks::chooser {

namespace {

/// FreeType counts in 64ths of a pixel.
inline constexpr long kSubpixels = 64;
/// The letters' size and the place of their foot, of a line's height.
inline constexpr float kLetters = 0.8F;
inline constexpr float kFoot = 0.78F;
inline constexpr std::size_t kTexel = 4;

} // namespace

void Typeface::Close::operator()(FT_LibraryRec_ *library) const {
  FT_Done_FreeType(library);
}

void Typeface::Close::operator()(FT_FaceRec_ *face) const {
  FT_Done_Face(face);
}

Typeface::Typeface(std::span<const std::uint8_t> file) {
  FT_Library library = nullptr;
  if (FT_Init_FreeType(&library) != 0) {
    throw std::runtime_error("FreeType does not start");
  }
  library_.reset(library);
  FT_Face face = nullptr;
  if (FT_New_Memory_Face(library, file.data(), static_cast<FT_Long>(file.size()), 0, &face) != 0) {
    throw std::runtime_error("the game's typeface cannot be used");
  }
  face_.reset(face);
}

snowdrop::Picture Typeface::line(std::string_view text, std::uint32_t size) const {
  FT_Face face = face_.get();
  FT_Set_Pixel_Sizes(face, 0, static_cast<FT_UInt>(static_cast<float>(size) * kLetters));
  long width = 0;
  for (const char letter : text) {
    if (FT_Load_Char(face, static_cast<unsigned char>(letter), FT_LOAD_DEFAULT) == 0) {
      width += face->glyph->advance.x / kSubpixels;
    }
  }
  snowdrop::Picture picture{.width = static_cast<std::uint32_t>(std::max(width, 1L)), .height = size, .texels = {}};
  picture.texels.resize(std::size_t{picture.width} * size * kTexel, 0xFF);
  for (std::size_t alpha = kTexel - 1; alpha < picture.texels.size(); alpha += kTexel) {
    picture.texels[alpha] = 0;
  }
  const long foot = static_cast<long>(static_cast<float>(size) * kFoot);
  long pen = 0;
  for (const char letter : text) {
    if (FT_Load_Char(face, static_cast<unsigned char>(letter), FT_LOAD_RENDER) != 0) {
      continue;
    }
    const FT_GlyphSlot glyph = face->glyph;
    for (long row = 0; row < static_cast<long>(glyph->bitmap.rows); ++row) {
      for (long column = 0; column < static_cast<long>(glyph->bitmap.width); ++column) {
        const long x = pen + glyph->bitmap_left + column;
        const long y = foot - glyph->bitmap_top + row;
        if (x < 0 || y < 0 || x >= static_cast<long>(picture.width) || y >= static_cast<long>(size)) {
          continue;
        }
        std::uint8_t &alpha = picture.texels[(static_cast<std::size_t>((y * picture.width) + x) * kTexel) + 3];
        alpha = std::max(alpha, glyph->bitmap.buffer[(row * glyph->bitmap.pitch) + column]);
      }
    }
    pen += glyph->advance.x / kSubpixels;
  }
  return picture;
}

} // namespace sparks::chooser
