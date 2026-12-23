#include "scripted_controller.h"

namespace sparks {

namespace {

bool is_centred(const switchport::input::Stick &stick) {
  return stick.x == 0 && stick.y == 0;
}

} // namespace

void ScriptedController::hold(const switchport::input::ControllerState &state) {
  const std::lock_guard lock(mutex_);
  state_ = state;
}

switchport::input::ControllerStates ScriptedController::sample() {
  switchport::input::ControllerStates states{};
  if (player_ != nullptr) {
    states = player_->sample();
  }
  const std::lock_guard lock(mutex_);
  const bool is_held = state_.buttons != 0 || !is_centred(state_.left) || !is_centred(state_.right);
  if (is_held || player_ == nullptr) {
    states[0] = state_;
  }
  return states;
}

void ScriptedController::rumble(std::size_t player, bool right_side, const switchport::input::Rumble &value) {
  if (player_ != nullptr) {
    player_->rumble(player, right_side, value);
  }
}

} // namespace sparks
