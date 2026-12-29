#pragma once

#include "switchport/game/game.h"

#include <atomic>
#include <cstdint>

namespace sparks::snowdrop {

/// A size of pictures, 16 to 9.
struct Pictures {
  std::uint16_t width;
  std::uint16_t height;
};
[[nodiscard]] Pictures pictures_of(long lines);

/// The most bytes the engine may take for its render targets when its pictures have `kMostLines`.
[[nodiscard]] std::uint32_t most_render_target_bytes();

/// How large the engine's pictures are, also while the game runs. See docs/picture-size.md.
class PictureSize {
public:
  /// Where a game's program keeps the two sizes of its display, one for the television and one for the hand.
  struct Places {
    /// Gives the display in x0 a second size, x1.
    std::uint64_t set_second;
    /// Whether x1 is the size itself or its address.
    bool takes_address;
    /// Has the display in x0 use its second size when w1 is 1.
    std::uint64_t use_second;
    /// Returns the display.
    std::uint64_t current;
    /// An instruction and then the call of `set_second` for the new display.
    std::uint64_t made;
    /// One turn of the main loop.
    std::uint64_t turn;
    /// The four that send the picture of the turn before to the screen.
    std::uint64_t open;
    std::uint64_t pending;
    std::uint64_t send;
    std::uint64_t close;
    /// The three that queue a function for the drawing, wait for its task and let go of the task.
    std::uint64_t queue;
    std::uint64_t wait;
    std::uint64_t release;
    /// Holds the address of the operations of the engine's function objects that hold a plain pointer.
    std::uint64_t plain_function;
    /// Makes the window anew when its size changed, and takes the next picture from it.
    std::uint64_t take_picture;
    /// Where it sets w1 for `use_second` on a television.
    std::uint64_t docked;
    /// Sets the part of the picture's width and height that scenes are drawn at, s0.
    std::uint64_t set_scene;
    /// Each holds the address of one of the three values it writes: the part, whether it is not the whole, and that
    /// it changed.
    std::uint64_t scene_part;
    std::uint64_t scene_is_smaller;
    std::uint64_t scene_changed;
  };

  /// Before the game starts, which has `lines` from the start.
  PictureSize(switchport::kernel::Process &process, const Places &places, long lines);

  /// From one of the game's next pictures on. Any thread.
  void set(long lines);
  /// The same for the part of the picture's width and height that scenes are drawn at.
  void set_scene(float part);

private:
  void use_second_size(switchport::kernel::Process &process, const Places &places) const;
  /// The function for the drawing, which finds the wanted size at `size`.
  static std::uint64_t make_change(switchport::kernel::Process &process, const Places &places, std::uint64_t size);
  void change_between_pictures(switchport::kernel::Process &process, const Places &places);

  void own_scene_part(switchport::kernel::Process &process, const Places &places);
  void write_scene_part() const;

  Places places_;
  long lines_;
  std::atomic<float> scene_ = 1;
  std::atomic<bool> scene_waits_ = false;
  /// As the engine keeps a size: the width in the low half, the height in the high one. 0 when nothing is to change.
  std::atomic<std::uint64_t> wanted_ = 0;
};

} // namespace sparks::snowdrop
