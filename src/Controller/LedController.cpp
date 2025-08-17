#include "LedController.h"
#include "../Utils/Log.h"
#include <fstream>

LedController::LedController(const std::string& ledPath) : path(ledPath) {}

void LedController::turnOn() {
    std::ofstream f(path);
    if (f) {
        f << "1";
        state = true;
        LOG_INFO("LED turned ON");
    } else {
        LOG_ERROR("Failed to open %s", path.c_str());
    }
}

void LedController::turnOff() {
    std::ofstream f(path);
    if (f) {
        f << "0";
        state = false;
        LOG_INFO("LED turned OFF");
    } else {
        LOG_ERROR("Failed to open %s", path.c_str());
    }
}

void LedController::toggle() {
    if (state) turnOff(); else turnOn();
}

bool LedController::isOn() const {
    return state;
}
