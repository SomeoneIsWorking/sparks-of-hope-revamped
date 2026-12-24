#pragma once

#include "switchport/loader/package_files.h"

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace sparks::snowdrop {

/// The archive of the game's data (sdf), read from the player's packages while no game runs. The format is written down
/// in the decomp, tools/archive.py.
class DataArchive {
public:
  /// Throws `std::runtime_error` when the index is not one this reads.
  explicit DataArchive(const switchport::loader::GamePackages &packages);

  /// Throws `std::runtime_error` when there is no such file or it is damaged.
  [[nodiscard]] std::vector<std::uint8_t> read(std::string_view name) const;

private:
  /// A run of bytes in one part of the archive, in compressed pages.
  struct Piece {
    std::uint32_t part = 0;
    std::uint64_t offset = 0;
    std::uint64_t size = 0;
    /// Their stored sizes, 0 for a whole page as it is; empty when no page is compressed.
    std::vector<std::uint32_t> pages;
  };

  [[nodiscard]] std::vector<Piece> find(std::string_view name) const;
  [[nodiscard]] std::vector<Piece> read_pieces(std::size_t at, std::uint32_t count) const;
  [[nodiscard]] std::uint64_t number(std::size_t &at, std::size_t bytes) const;
  void read_piece(const Piece &piece, std::vector<std::uint8_t> &out) const;

  switchport::loader::PackageFiles files_;
  /// The names as a tree of shared beginnings, each with its pieces.
  std::vector<std::uint8_t> tree_;
};

} // namespace sparks::snowdrop
