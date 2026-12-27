#pragma once
#include <Arduino.h>
#include "Config.h"
#include "TempSensor.h"
#include "RelayController.h"
#include "BuzzerController.h"
#include "SettingsStorage.h"

class DualBrooderController {
private:
    TempSensor sensor;
    RelayController mainRelay;
    RelayController boosterRelay;
    BuzzerController buzzer;

    RamStorage& ramStore;
    EepromStorage& eepromStore;
    SettingsStorage* activeStorage;

    BrooderSettings settings;
    bool eepromEnabled = DEFAULT_USE_EEPROM;
    bool bulbForce = false;
    bool systemLockedFault = false;

    // Non-blocking timers
    unsigned long lastSensorReadTime = 0;

    // Sensor health & stuck-sensor tracking
    uint8_t consecutiveBadReads = 0;
    bool trackingHeatRise = false;
    unsigned long heatStartTime = 0;
    float heatStartTemp = 0.0f;

    // Weekly temperature thresholds
    float targetOnTemp = 0.0f;
    float targetOffTemp = 0.0f;

    static constexpr int ADDR_EEPROM_FLAG = 0;
    static constexpr uint8_t FLAG_ON  = 0xE1;
    static constexpr uint8_t FLAG_OFF = 0xE0;

    void applyWeekThresholds();
    void forceBothBulbsOn(unsigned long now);
    void setHeaters(bool desiredState, unsigned long now);
    void emergencyShutoff();
    void printHelpAndStatus();
    void handleSerialCommands();
    void logStatus(float temp);

public:
    DualBrooderController(uint8_t dhtPin, uint8_t dhtType, uint8_t r1Pin, uint8_t r2Pin,
                          RamStorage& rStore, EepromStorage& eStore,
                          uint8_t buzPin = BUZZER_PIN);

    void begin();
    void update();
};
