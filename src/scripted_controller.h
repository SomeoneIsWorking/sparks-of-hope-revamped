#pragma once

#include "switchport/input/controller_state.h"

#include <mutex>

namespace sparks {

/// Lets whoever drives the run hold player one's controller; the player's own counts while nothing is held.
class ScriptedController final : public switchport::input::ControllerSource {
public:
  /// `player` may be null and outlives this.
  explicit ScriptedController(switchport::input::ControllerSource *player) : player_(player) {}

  void hold(const switchport::input::ControllerState &state);

  switchport::input::ControllerStates sample() override;
  void rumble(std::size_t player, bool right_side, const switchport::input::Rumble &value) override;

private:
  switchport::input::ControllerSource *player_;
  std::mutex mutex_;
  switchport::input::ControllerState state_{.connected = true};
};

} // namespace sparks
