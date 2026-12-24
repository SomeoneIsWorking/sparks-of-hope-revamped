#pragma once

#include "snowdrop/title_art.h"

#include <cstdint>
#include <memory>
#include <span>
#include <string_view>

struct FT_LibraryRec_;
struct FT_FaceRec_;

namespace sparks::chooser {

/// Draws lines of text in one typeface.
class Typeface {
public:
  /// `file` is a TrueType file and outlives this. Throws `std::runtime_error` when it is not one.
  explicit Typeface(std::span<const std::uint8_t> file);

  /// White text on nothing, `size` pixels from line to line. The picture's height is `size`.
  [[nodiscard]] snowdrop::Picture line(std::string_view text, std::uint32_t size) const;

private:
  struct Close {
    void operator()(FT_LibraryRec_ *library) const;
    void operator()(FT_FaceRec_ *face) const;
  };
  std::unique_ptr<FT_LibraryRec_, Close> library_;
  std::unique_ptr<FT_FaceRec_, Close> face_;
};

} // namespace sparks::chooser
