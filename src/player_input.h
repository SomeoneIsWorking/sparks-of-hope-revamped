#pragma once

#include "switchport/input/controller_state.h"

#include <atomic>
#include <cstdint>
#include <mutex>

namespace sparks {

/// The players' controllers on their way to the game, watched for the press that skips the opening.
class PlayerInput final : public switchport::input::ControllerSource {
public:
  /// `players` outlives this. Without it, as in a hidden run, the first controller is there and nobody touches it.
  explicit PlayerInput(switchport::input::ControllerSource *players) : players_(players) {}

  /// Whether any player pressed A or + since the last call. A button held since before the first sample does not count.
  [[nodiscard]] bool take_confirm();

  /// What the first controller has besides what its player does.
  struct Held {
    std::uint64_t buttons = 0;
    switchport::input::Stick left;
    switchport::input::Stick right;
  };
  /// Holds these too, inside the game alone, until the next call. From any thread.
  void hold(const Held &held);

  switchport::input::ControllerStates sample() override;
  void rumble(std::size_t player, bool right_side, const switchport::input::Rumble &value) override;

private:
  switchport::input::ControllerSource *players_;
  std::mutex mutex_;
  Held also_held_;
  std::uint64_t held_before_ = ~std::uint64_t{0};
  std::atomic<bool> confirmed_ = false;
};

} // namespace sparks
