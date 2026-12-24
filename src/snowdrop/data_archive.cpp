#include "snowdrop/data_archive.h"

#include <zstd.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstring>
#include <format>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>

namespace sparks::snowdrop {

namespace {

inline constexpr std::string_view kFolder = "moria/sdf/nx/data/";
inline constexpr std::uint32_t kPage = 0x10000;
/// No index is this large.
inline constexpr std::uint32_t kMostIndexBytes = 64U << 20U;

struct IndexHeader {
  std::array<char, 4> magic;
  std::uint32_t version;
  std::uint32_t size;
  std::uint32_t stored;
  std::uint32_t unknown;
  std::uint32_t parts;
  std::uint32_t textures;
};
inline constexpr std::array kMagic{'W', 'E', 'S', 'T'};
inline constexpr std::uint32_t kVersion = 0x16;
/// "massive", 32 bytes and "ubisoft".
inline constexpr std::size_t kIdBytes = 0x30;
inline constexpr std::size_t kSignatureBytes = 0x140;
inline constexpr std::size_t kTextureBytes = 204;

/// What a byte of the tree starts: up to this, a piece of a name of that many letters.
inline constexpr std::uint8_t kLongestName = 0x1F;

[[noreturn]] void throw_damaged() {
  throw std::runtime_error("the index of the game's data is damaged");
}

void unpack(std::span<const std::uint8_t> stored, std::span<std::uint8_t> out) {
  if (ZSTD_decompress(out.data(), out.size(), stored.data(), stored.size()) != out.size()) {
    throw std::runtime_error("the game's data is damaged");
  }
}

std::string part_name(std::uint32_t part, char separator) {
  constexpr std::string_view kGroups = "ABCD";
  const char group = kGroups[std::min<std::size_t>(part / 1000, kGroups.size() - 1)];
  return std::format("{}sdf{}{}{}{:04}.sdfdata", kFolder, separator, group, separator, part);
}

} // namespace

DataArchive::DataArchive(const switchport::loader::GamePackages &packages) : files_(packages.open_files(0)) {
  const auto index = files_.find(std::string(kFolder) + "sdf.sdftoc");
  if (!index || index->size < sizeof(IndexHeader)) {
    throw std::runtime_error("the game has no index of its data");
  }
  std::vector<std::uint8_t> bytes(index->size);
  files_.read(*index, 0, bytes);
  IndexHeader header{};
  std::memcpy(&header, bytes.data(), sizeof(header));
  if (header.magic != kMagic || header.version != kVersion || header.size > kMostIndexBytes) {
    throw_damaged();
  }
  std::size_t at = sizeof(header) + kIdBytes;
  if (at >= bytes.size()) {
    throw_damaged();
  }
  at += 1 + (bytes[at] != 0 ? kSignatureBytes : 0);
  at += (header.parts * (sizeof(std::uint32_t) + kIdBytes)) + (header.textures * kTextureBytes);
  if (at + header.stored > bytes.size()) {
    throw_damaged();
  }
  tree_.resize(header.size);
  unpack(std::span(bytes).subspan(at, header.stored), tree_);
}

std::uint64_t DataArchive::number(std::size_t &at, std::size_t bytes) const {
  if (at + bytes > tree_.size()) {
    throw_damaged();
  }
  std::uint64_t value = 0;
  std::memcpy(&value, tree_.data() + at, bytes);
  at += bytes;
  return value;
}

std::vector<DataArchive::Piece> DataArchive::find(std::string_view name) const {
  std::vector<std::pair<std::size_t, std::string_view>> waiting{{0, name}};
  while (!waiting.empty()) {
    auto [at, rest] = waiting.back();
    waiting.pop_back();
    while (true) {
      const auto kind = static_cast<std::uint8_t>(number(at, 1));
      if (kind == 0) {
        throw_damaged();
      }
      if (kind <= kLongestName) {
        if (at + kind > tree_.size()) {
          throw_damaged();
        }
        if (!rest.starts_with(std::string_view(reinterpret_cast<const char *>(tree_.data()) + at, kind))) {
          break;
        }
        rest.remove_prefix(kind);
        at += kind;
      } else if (kind >= 'A' && kind <= 'Z') {
        if (rest.empty()) {
          return read_pieces(at, static_cast<std::uint32_t>(kind - 'A') & 7U);
        }
        break;
      } else {
        // A fork: one branch follows, the other is at this place.
        waiting.emplace_back(number(at, sizeof(std::uint32_t)), rest);
      }
    }
  }
  throw std::runtime_error("the game's data has no " + std::string(name));
}

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters): a place in the tree and how many
std::vector<DataArchive::Piece> DataArchive::read_pieces(std::size_t at, std::uint32_t count) const {
  std::vector<Piece> pieces;
  if (count == 0) {
    return pieces;
  }
  at += sizeof(std::uint32_t);
  const std::size_t skipped = number(at, 1) & 3U;
  at += skipped;
  for (std::uint32_t index = 0; index < count; ++index) {
    const std::uint64_t layout = number(at, 1);
    const std::size_t width = (layout & 3U) + 1;
    Piece piece;
    piece.size = number(at, width);
    const std::uint64_t stored = (layout & 0x20U) != 0 ? number(at, width) : 0;
    piece.offset = number(at, layout >> 2U & 7U);
    piece.part = static_cast<std::uint32_t>(number(at, 2));
    const std::uint64_t pages = (piece.size + kPage - 1) / kPage;
    if (stored != 0 && pages <= 1) {
      piece.pages.push_back(static_cast<std::uint32_t>(stored));
    } else if (stored != 0) {
      for (std::uint64_t page = 0; page < pages; ++page) {
        piece.pages.push_back(static_cast<std::uint32_t>(number(at, 2)));
      }
    }
    pieces.push_back(std::move(piece));
  }
  return pieces;
}

void DataArchive::read_piece(const Piece &piece, std::vector<std::uint8_t> &out) const {
  // The two games write these names differently.
  auto part = files_.find(part_name(piece.part, '_'));
  if (!part) {
    part = files_.find(part_name(piece.part, '-'));
  }
  if (!part) {
    throw std::runtime_error("a part of the game's data is missing");
  }
  const std::size_t start = out.size();
  out.resize(start + piece.size);
  const std::span<std::uint8_t> target = std::span(out).subspan(start);
  if (piece.pages.empty()) {
    files_.read(*part, piece.offset, target);
    return;
  }
  std::uint64_t at = piece.offset;
  std::vector<std::uint8_t> stored;
  for (std::size_t page = 0; page < piece.pages.size(); ++page) {
    const std::size_t done = page * kPage;
    const std::span<std::uint8_t> wanted = target.subspan(done, std::min<std::size_t>(kPage, target.size() - done));
    const std::size_t size = piece.pages[page] != 0 ? piece.pages[page] : wanted.size();
    if (size == wanted.size()) {
      files_.read(*part, at, wanted);
    } else {
      stored.resize(size);
      files_.read(*part, at, stored);
      unpack(stored, wanted);
    }
    at += size;
  }
}

std::vector<std::uint8_t> DataArchive::read(std::string_view name) const {
  std::vector<std::uint8_t> bytes;
  for (const Piece &piece : find(name)) {
    read_piece(piece, bytes);
  }
  return bytes;
}

} // namespace sparks::snowdrop
