#include "scripted_controller.h"

namespace sparks {

void ScriptedController::hold(const switchport::input::ControllerState& state) {
    const std::lock_guard lock(mutex_);
    state_ = state;
}

switchport::input::ControllerStates ScriptedController::sample() {
    const std::lock_guard lock(mutex_);
    return {state_};
}

void ScriptedController::rumble(std::size_t /*player*/, bool /*right_side*/, const switchport::input::Rumble& /*value*/) {}

} // namespace sparks
