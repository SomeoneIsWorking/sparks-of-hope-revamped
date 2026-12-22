#pragma once

#include "switchport/input/controller_state.h"

#include <mutex>

namespace sparks {

/// Player one's controller, held by whoever drives the run.
class ScriptedController final : public switchport::input::ControllerSource {
public:
    void hold(const switchport::input::ControllerState& state);

    switchport::input::ControllerStates sample() override;
    void rumble(std::size_t player, bool right_side, const switchport::input::Rumble& value) override;

private:
    std::mutex mutex_;
    switchport::input::ControllerState state_{.connected = true};
};

} // namespace sparks
