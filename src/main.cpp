#include "config.h"
#include "control_channel.h"
#include "scripted_controller.h"

#include <lucent/log.h>

#include <exception>

int main() {
    try {
        const sparks::Config config = sparks::read_config();
        sparks::ScriptedController controller;
        switchport::Game game(config.game, controller);
        const sparks::ControlChannel control(config.control_port, game, controller);
        lucent::info("sparks", "Sparks of Hope {}", game.version());
        game.start();
        game.process().wait();
        return 0;
    } catch (const std::exception& error) {
        lucent::error("sparks", "{}", error.what());
        return 1;
    }
}
