#include "SystemAlertController.hpp"
#include <cstdlib>
#include <iostream>

namespace {
bool runIfSet(const char* envName) {
    if (!envName) {
        return false;
    }

    const char* cmd = std::getenv(envName);
    if (!cmd || cmd[0] == '\0') {
        return false;
    }

    return std::system(cmd) == 0;
}
}

SystemAlertController::SystemAlertController() {
}

void SystemAlertController::handleSystemEvent(const SystemEvent& event) {
    switch (event.type) {
        case EventType::SENSOR_ERROR:
            handleSensorError();
            break;
        case EventType::LOW_BATTERY:
            handleLowBattery(event.navCommand.level);
            break;
        default:
            // Obstacle, fall and startup events are handled by the
            // navigation and emergency paths, not by system alerts.
            break;
    }
}

void SystemAlertController::handleSensorError() {
    std::cout << "[SYSTEM] Sensor error: navigation output stopped" << std::endl;

    // A lost sensor means the user is no longer being guided,
    // so use the most noticeable audio pattern.
    runIfSet("HVEST_AUDIO_CONTINUOUS_CMD");
}

void SystemAlertController::handleLowBattery(AlertLevel level) {
    if (level == AlertLevel::CRITICAL) {
        std::cout << "[SYSTEM] Battery critical" << std::endl;
        runIfSet("HVEST_AUDIO_FAST_CMD");
    } else if (level == AlertLevel::FAR) {
        std::cout << "[SYSTEM] Battery low" << std::endl;
        runIfSet("HVEST_AUDIO_SLOW_CMD");
    }
}
