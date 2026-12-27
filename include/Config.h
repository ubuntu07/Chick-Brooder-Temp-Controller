#pragma once
#include <Arduino.h>

// Sensor Configuration
constexpr uint8_t DHT_PIN  = 2;
constexpr uint8_t DHT_TYPE = 11; // DHT22; use 11 for DHT11

// Relay Pins
constexpr uint8_t RELAY_1_PIN = 7; // Main 50W ceramic bulb
constexpr uint8_t RELAY_2_PIN = 8; // Booster 50W ceramic bulb

// Default Startup Settings
constexpr bool DEFAULT_USE_EEPROM      = false;
constexpr bool DEFAULT_BOOSTER_ENABLED = false;
constexpr uint8_t DEFAULT_CHICK_WEEK   = 1;

// Timers & Failsafe Limits
constexpr unsigned long SENSOR_READ_INTERVAL_MS = 2000UL;   // Read DHT every 2 seconds
constexpr unsigned long MIN_SWITCH_INTERVAL_MS  = 15000UL;  // 15 sec relay anti-flicker cooldown
constexpr unsigned long MAX_HEATING_NO_RISE_MS  = 900000UL; // 15 min max heating without +0.5C rise
constexpr float MIN_EXPECTED_TEMP_RISE_C        = 0.5f;
constexpr uint8_t MAX_BAD_READINGS              = 3;
constexpr float MIN_VALID_TEMP                  = 15.0f;
constexpr float MAX_VALID_TEMP                  = 45.0f;

// Shared Settings Data Structure
struct BrooderSettings {
    bool boosterEnabled;
    uint8_t chickWeek;
};
