#include "snowdrop/title_art.h"

#include "snowdrop/data_archive.h"

#include "switchport/nvn/stored_picture.h"

#define BCDEC_IMPLEMENTATION
#include <bcdec.h>

#include <span>
#include <stdexcept>

namespace sparks::snowdrop {

namespace {

inline constexpr std::string_view kTypeface = "font/liberationsans-bold.ttf";
inline constexpr std::size_t kTexel = 4;
/// A block of BC7 is 4x4 texels in 16 bytes.
inline constexpr std::uint32_t kBlock = 4;

std::vector<std::uint8_t> unpack_bc7(std::span<const std::uint8_t> stored, const PictureFile &file) {
  const std::size_t across = file.width / kBlock;
  const std::size_t down = file.height / kBlock;
  if (stored.size() < across * down * BCDEC_BC7_BLOCK_SIZE) {
    throw std::runtime_error("a picture is shorter than its size");
  }
  const std::size_t row_bytes = std::size_t{file.width} * kTexel;
  std::vector<std::uint8_t> texels(row_bytes * file.height);
  for (std::size_t block = 0; block < across * down; ++block) {
    const std::size_t at = (block / across * kBlock * row_bytes) + (block % across * kBlock * kTexel);
    bcdec_bc7(stored.data() + (block * BCDEC_BC7_BLOCK_SIZE), texels.data() + at, static_cast<int>(row_bytes));
  }
  return texels;
}

Picture load(const PictureFile &file, const DataArchive &archive) {
  const std::vector<std::uint8_t> bytes = archive.read(file.name);
  if (bytes.size() < file.header) {
    throw std::runtime_error("a picture is shorter than its size");
  }
  const std::span stored = std::span(bytes).subspan(file.header);
  return {.width = file.width,
          .height = file.height,
          .texels = file.form == PictureFile::Form::Bc7Rows
                        ? unpack_bc7(stored, file)
                        : switchport::nvn::unpack_astc_5x5(stored, file.width, file.height)};
}

Picture cut(const Picture &whole, const Part &part) {
  Picture picture{.width = part.width, .height = part.height, .texels = {}};
  picture.texels.reserve(std::size_t{part.width} * part.height * kTexel);
  for (std::size_t row = part.y; row < std::size_t{part.y} + part.height; ++row) {
    const std::span line =
        std::span(whole.texels).subspan(((row * whole.width) + part.x) * kTexel, part.width * kTexel);
    picture.texels.insert(picture.texels.end(), line.begin(), line.end());
  }
  return picture;
}

} // namespace

LoadedArt load_art(const TitleArt &art, const switchport::loader::GamePackages &packages) {
  const DataArchive archive(packages);
  return {.scene = cut(load(art.scene, archive), art.scene_part),
          .wordmark = load(art.wordmark, archive),
          .typeface = archive.read(kTypeface)};
}

} // namespace sparks::snowdrop
