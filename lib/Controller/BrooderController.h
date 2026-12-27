#pragma once
#include <DHT.h>
#include "Config.h"
#include "SettingsStorage.h"

class DualBrooderController {
private:
    DHT sensor;
    RamStorage& ramStore;
    EepromStorage& eepromStore;
    SettingsStorage* activeStorage;

    BrooderSettings settings;
    bool eepromEnabled = DEFAULT_USE_EEPROM;
    bool bulbForce = false;

    uint8_t mainPin;
    uint8_t boosterPin;

    bool mainOn = false;
    bool boosterOn = false;
    bool systemLockedFault = false;

    unsigned long lastSensorReadTime = 0;
    unsigned long lastMainSwitchTime = 0;
    unsigned long lastBoosterSwitchTime = 0;

    uint8_t consecutiveBadReads = 0;
    bool trackingHeatRise = false;
    unsigned long heatStartTime = 0;
    float heatStartTemp = 0.0f;

    float targetOnTemp = 34.0f;
    float targetOffTemp = 35.5f;

    static constexpr int ADDR_EEPROM_FLAG = 0;
    static constexpr uint8_t FLAG_ON  = 0xE1;
    static constexpr uint8_t FLAG_OFF = 0xE0;

    void applyWeekThresholds();
    void writeRelay(uint8_t pin, bool turnOn);
    void forceBothBulbsOn(unsigned long now);
    void setHeaters(bool desiredState, unsigned long now);
    void emergencyShutoff();
    void printHelpAndStatus();
    void handleSerialCommands();

public:
    DualBrooderController(uint8_t dhtPin, uint8_t dhtType, uint8_t r1, uint8_t r2,
                          RamStorage& rStore, EepromStorage& eStore);

    void begin();
    void update();
};
