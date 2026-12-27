#include "RelayController.h"

RelayController::RelayController(uint8_t relayPin, bool isActiveLow)
    : pin(relayPin), activeLow(isActiveLow) {}

void RelayController::writeHardware(bool turnOn) {
    if (activeLow) {
        digitalWrite(pin, turnOn ? LOW : HIGH);
    } else {
        digitalWrite(pin, turnOn ? HIGH : LOW);
    }
}

void RelayController::begin() {
    pinMode(pin, OUTPUT);
    forceOff();
}

bool RelayController::isOn() const {
    return state;
}

void RelayController::setState(bool turnOn, unsigned long now) {
    if (state != turnOn) {
        state = turnOn;
        lastSwitchTime = now;
        writeHardware(state);
    }
}

bool RelayController::setStateWithCooldown(bool turnOn, unsigned long now, unsigned long cooldownMs) {
    if (state == turnOn) return false;
    if (now - lastSwitchTime < cooldownMs) return false;

    state = turnOn;
    lastSwitchTime = now;
    writeHardware(state);
    return true;
}

void RelayController::resetCooldown(unsigned long now, unsigned long cooldownMs) {
    lastSwitchTime = now - cooldownMs;
}

void RelayController::forceOff() {
    state = false;
    writeHardware(false);
}
