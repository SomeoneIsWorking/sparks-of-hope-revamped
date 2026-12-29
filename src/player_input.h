#pragma once

#include "switchport/input/controller_state.h"

#include <atomic>
#include <cstdint>

namespace sparks {

/// The players' controllers on their way to the game, watched for the press that skips the opening.
class PlayerInput final : public switchport::input::ControllerSource {
public:
  /// `players` outlives this. Without it, as in a hidden run, the first controller is there and nobody touches it.
  explicit PlayerInput(switchport::input::ControllerSource *players) : players_(players) {}

  /// Whether any player pressed A or + since the last call. A button held since before the first sample does not count.
  [[nodiscard]] bool take_confirm();

  /// Holds these buttons of the first controller too, inside the game alone, until the next call.
  void hold(std::uint64_t buttons) {
    also_held_ = buttons;
  }

  switchport::input::ControllerStates sample() override;
  void rumble(std::size_t player, bool right_side, const switchport::input::Rumble &value) override;

private:
  switchport::input::ControllerSource *players_;
  std::atomic<std::uint64_t> also_held_ = 0;
  std::uint64_t held_before_ = ~std::uint64_t{0};
  std::atomic<bool> confirmed_ = false;
};

} // namespace sparks
