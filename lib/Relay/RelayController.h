#pragma once
#include <Arduino.h>

class RelayController {
private:
    uint8_t pin;
    bool state = false;
    bool activeLow;
    unsigned long lastSwitchTime = 0;

    void writeHardware(bool turnOn);

public:
    RelayController(uint8_t relayPin, bool isActiveLow = true);

    void begin();
    bool isOn() const;
    void setState(bool turnOn, unsigned long now);
    bool setStateWithCooldown(bool turnOn, unsigned long now, unsigned long cooldownMs);
    void resetCooldown(unsigned long now, unsigned long cooldownMs);
    void forceOff();
};
