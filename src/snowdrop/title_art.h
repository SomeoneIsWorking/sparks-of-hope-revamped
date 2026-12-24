#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <vector>

namespace switchport::loader {
class GamePackages;
}

namespace sparks::snowdrop {

/// A picture of a game's own among its data.
struct PictureFile {
  enum class Form : std::uint8_t { Astc5x5, Bc7Rows };

  std::string_view name;
  Form form = Form::Astc5x5;
  /// Bytes before the picture itself.
  std::size_t header = 0;
  std::uint32_t width = 0;
  std::uint32_t height = 0;
};

/// The part of a picture that shows something.
struct Part {
  std::uint32_t x = 0;
  std::uint32_t y = 0;
  std::uint32_t width = 0;
  std::uint32_t height = 0;
};

/// What stands for a game before it runs.
struct TitleArt {
  PictureFile scene;
  Part scene_part;
  /// What of the scene is to stay in sight where not all of it fits, as shares of its size.
  float focus_x = 0.5F;
  float focus_y = 0.5F;
  /// The game's name as it writes it.
  PictureFile wordmark;
};

/// Rows of texels, with red in the first byte and alpha in the last.
struct Picture {
  std::uint32_t width = 0;
  std::uint32_t height = 0;
  std::vector<std::uint8_t> texels;
};

struct LoadedArt {
  Picture scene;
  Picture wordmark;
  /// A typeface both games carry, as a TrueType file.
  std::vector<std::uint8_t> typeface;
};

/// Reads the art from the player's packages. Throws `std::runtime_error` when any of it is missing.
[[nodiscard]] LoadedArt load_art(const TitleArt &art, const switchport::loader::GamePackages &packages);

} // namespace sparks::snowdrop
