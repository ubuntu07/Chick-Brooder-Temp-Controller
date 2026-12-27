#pragma once
#include <Arduino.h>

// =========================================================================
// 1. HARDWARE PINS & SENSOR TYPE
// =========================================================================
constexpr uint8_t DHT_PIN     = 2;
constexpr uint8_t DHT_TYPE    = 11; // DHT11 (11); use 22 for DHT22
constexpr uint8_t RELAY_1_PIN = 7;     // Main 50W ceramic bulb
constexpr uint8_t RELAY_2_PIN = 8;     // Booster 50W ceramic bulb
constexpr uint8_t BUZZER_PIN  = 11;    // Passive/Active Buzzer

// =========================================================================
// 2. DEFAULT STARTUP SETTINGS
// =========================================================================
constexpr bool DEFAULT_USE_EEPROM      = false;
constexpr bool DEFAULT_BOOSTER_ENABLED = false;
constexpr uint8_t DEFAULT_CHICK_WEEK   = 1;

// =========================================================================
// 3. TEMPERATURE THRESHOLDS & HYSTERESIS
// =========================================================================
constexpr float TEMP_HYSTERESIS_C = 1.0f;
constexpr float WEEK1_OFF_TEMP_C  = 35.5f;
constexpr float WEEK2_OFF_TEMP_C  = 32.5f;
constexpr float WEEK3_OFF_TEMP_C  = 29.5f;
constexpr float WEEK4_OFF_TEMP_C  = 26.5f;

// =========================================================================
// 4. TIMERS & FAILSAFE LIMITS
// =========================================================================
constexpr unsigned long SENSOR_READ_INTERVAL_MS = 2000UL;    // 2 seconds
constexpr unsigned long MIN_SWITCH_INTERVAL_MS  = 10000UL;   // 10 sec relay cooldown
constexpr unsigned long MAX_HEATING_NO_RISE_MS  = 1800000UL; // 30 min stuck-heat limit
constexpr float MIN_EXPECTED_TEMP_RISE_C        = 0.5f;
constexpr uint8_t MAX_BAD_READINGS              = 10;
constexpr float MIN_VALID_TEMP_C                = 15.0f;
constexpr float MAX_VALID_TEMP_C                = 45.0f;