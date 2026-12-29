#include "snowdrop/upscaling.h"

#include <algorithm>

namespace sparks::snowdrop {

namespace {

using switchport::nvn::TextureSize;

/// Along each side of the engine's table of graded colors, which only that pass reads.
constexpr std::uint32_t kGrades = 32;

bool is_grading_table(const TextureSize &texture) {
  return texture.width == kGrades && texture.height == kGrades && texture.depth == kGrades;
}

/// As wide for its height as the target, to a pixel, and smaller.
bool is_smaller_scene(const TextureSize &texture, const TextureSize &target) {
  const std::uint64_t across = std::uint64_t{texture.width} * target.height;
  const std::uint64_t down = std::uint64_t{texture.height} * target.width;
  return texture.width > kGrades && texture.width < target.width && texture.height < target.height &&
         std::max(across, down) - std::min(across, down) <= std::uint64_t{target.width} * 2;
}

} // namespace

switchport::nvn::Upscaling::FindScene find_scene() {
  return [](const TextureSize &target, std::span<const TextureSize> textures) -> std::optional<std::size_t> {
    if (std::ranges::none_of(textures, is_grading_table)) {
      return std::nullopt;
    }
    const auto scene = std::ranges::find_if(textures, [&target](const TextureSize &texture) {
      return is_smaller_scene(texture, target);
    });
    return scene == textures.end() ? std::nullopt : std::optional(static_cast<std::size_t>(scene - textures.begin()));
  };
}

} // namespace sparks::snowdrop
