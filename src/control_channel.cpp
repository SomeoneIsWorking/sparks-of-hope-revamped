#include "control_channel.h"

#include <lucent/log.h>

#include <charconv>
#include <cmath>
#include <stdexcept>

namespace sparks {

namespace {

using switchport::input::ControllerState;

struct NamedButton {
    std::string_view name;
    std::uint64_t bit;
};

constexpr std::array<NamedButton, 16> kButtons = {{{"a", switchport::input::kA},
                                                   {"b", switchport::input::kB},
                                                   {"x", switchport::input::kX},
                                                   {"y", switchport::input::kY},
                                                   {"l", switchport::input::kL},
                                                   {"r", switchport::input::kR},
                                                   {"zl", switchport::input::kZL},
                                                   {"zr", switchport::input::kZR},
                                                   {"plus", switchport::input::kPlus},
                                                   {"minus", switchport::input::kMinus},
                                                   {"left", switchport::input::kLeft},
                                                   {"up", switchport::input::kUp},
                                                   {"right", switchport::input::kRight},
                                                   {"down", switchport::input::kDown},
                                                   {"stickl", switchport::input::kStickL},
                                                   {"stickr", switchport::input::kStickR}}};

std::int32_t axis(std::string_view text) {
    float value = 0;
    std::from_chars(text.data(), text.data() + text.size(), value);
    return static_cast<std::int32_t>(std::lround(std::clamp(value, -1.0F, 1.0F) * switchport::input::kStickRange));
}

/// "a=1&lx=0.5": the buttons and stick positions held from now on.
ControllerState parse_controller(std::string_view query) {
    ControllerState state{.connected = true};
    std::vector<lucent::http::FormField> fields;
    std::string error;
    lucent::http::parse_form_urlencoded(query, fields, error);
    for (const auto& field : fields) {
        for (const NamedButton& button : kButtons) {
            state.buttons |= field.name == button.name ? button.bit : 0;
        }
        if (field.name == "lx") {
            state.left.x = axis(field.value);
        } else if (field.name == "ly") {
            state.left.y = axis(field.value);
        } else if (field.name == "rx") {
            state.right.x = axis(field.value);
        } else if (field.name == "ry") {
            state.right.y = axis(field.value);
        }
    }
    return state;
}

} // namespace

ControlChannel::ControlChannel(std::uint16_t port, switchport::Game& game, ScriptedController& controller)
    : game_(game), controller_(controller), server_({.port = port}, [this](const lucent::http::Request& request) { return answer(request); }) {
    if (!server_.start()) {
        throw std::runtime_error("the control port is in use");
    }
    lucent::info("control", "listening on http://127.0.0.1:{}", server_.port());
}

lucent::http::Response ControlChannel::answer(const lucent::http::Request& request) {
    using lucent::http::Response;
    const std::string_view path = request.path();
    if (path == "/threads") {
        return Response::text(200, "OK", game_.process().describe());
    }
    if (path == "/controller") {
        controller_.hold(parse_controller(request.query()));
        return Response::text(200, "OK", "held\n");
    }
    if (path == "/quit") {
        game_.process().stop();
        return Response::text(200, "OK", "stopping\n");
    }
    return Response::text(404, "Not Found", "/threads /controller?a=1&lx=0.5 /quit\n");
}

} // namespace sparks
