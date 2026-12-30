#include "player_input.h"

namespace sparks {

namespace {

constexpr std::uint64_t kConfirming = std::uint64_t{switchport::input::kA} | std::uint64_t{switchport::input::kPlus};

void push(switchport::input::Stick &stick, const switchport::input::Stick &held) {
  if (held.x != 0 || held.y != 0) {
    stick = held;
  }
}

} // namespace

void PlayerInput::hold(const Held &held) {
  const std::scoped_lock lock(mutex_);
  also_held_ = held;
}

switchport::input::ControllerStates PlayerInput::sample() {
  switchport::input::ControllerStates states{};
  if (players_ != nullptr) {
    states = players_->sample();
  } else {
    states[0].connected = true;
  }
  {
    const std::scoped_lock lock(mutex_);
    states[0].buttons |= also_held_.buttons;
    push(states[0].left, also_held_.left);
    push(states[0].right, also_held_.right);
  }
  std::uint64_t held = 0;
  for (const switchport::input::ControllerState &state : states) {
    held |= state.buttons;
  }
  if ((held & ~held_before_ & kConfirming) != 0) {
    confirmed_ = true;
  }
  held_before_ = held;
  return states;
}

bool PlayerInput::take_confirm() {
  return confirmed_.exchange(false);
}

void PlayerInput::rumble(std::size_t player, bool right_side, const switchport::input::Rumble &value) {
  if (players_ != nullptr) {
    players_->rumble(player, right_side, value);
  }
}

} // namespace sparks
