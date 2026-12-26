#pragma once

#include "switchport/input/controller_state.h"

#include <atomic>
#include <cstdint>
#include <mutex>

namespace sparks {

/// Lets whoever drives the run hold player one's controller; the player's own counts while nothing is held.
class ScriptedController final : public switchport::input::ControllerSource {
public:
  /// `player` may be null and outlives this.
  explicit ScriptedController(switchport::input::ControllerSource *player) : player_(player) {}

  void hold(const switchport::input::ControllerState &state);
  /// Whether any player pressed A or + since the last call. A button held since before the first sample does not count.
  [[nodiscard]] bool take_confirm();

  switchport::input::ControllerStates sample() override;
  void rumble(std::size_t player, bool right_side, const switchport::input::Rumble &value) override;

private:
  switchport::input::ControllerSource *player_;
  std::uint64_t held_before_ = ~std::uint64_t{0};
  std::atomic<bool> confirmed_ = false;
  std::mutex mutex_;
  switchport::input::ControllerState state_{.connected = true};
};

} // namespace sparks
