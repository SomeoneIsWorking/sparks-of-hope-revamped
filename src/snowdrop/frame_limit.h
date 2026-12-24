#pragma once

#include <cstdint>

namespace sparks::snowdrop {

/// The most pictures a second the engine makes; its games leave it unset, which means 30. See docs/frame-rate.md.
class FrameLimit {
public:
  /// The place of the engine's own `fpslimit` option, read at every frame ahead of what the game's modes ask for.
  explicit FrameLimit(std::uint64_t option) : option_(option) {}

  /// Takes effect at the game's next frame. Up to 30 the game shows each picture for two refreshes, above for one.
  void set(float pictures_per_second);

private:
  std::uint64_t option_;
};

} // namespace sparks::snowdrop
