#include "BrooderController.h"
#include <EEPROM.h>

DualBrooderController::DualBrooderController(uint8_t dhtPin, uint8_t dhtType, uint8_t r1Pin, uint8_t r2Pin,
                                             RamStorage& rStore, EepromStorage& eStore, uint8_t buzPin)
    : sensor(dhtPin, dhtType, MIN_VALID_TEMP_C, MAX_VALID_TEMP_C),
      mainRelay(r1Pin, true),
      boosterRelay(r2Pin, true),
      buzzer(buzPin),
      ramStore(rStore),
      eepromStore(eStore),
      activeStorage(&rStore) {}

void DualBrooderController::applyWeekThresholds() {
    switch (settings.chickWeek) {
        case 1:  targetOffTemp = WEEK1_OFF_TEMP_C; break;
        case 2:  targetOffTemp = WEEK2_OFF_TEMP_C; break;
        case 3:  targetOffTemp = WEEK3_OFF_TEMP_C; break;
        case 4:
        default: targetOffTemp = WEEK4_OFF_TEMP_C; break;
    }
    targetOnTemp = targetOffTemp - TEMP_HYSTERESIS_C;
}

void DualBrooderController::forceBothBulbsOn(unsigned long now) {
    mainRelay.setState(true, now);
    boosterRelay.setState(true, now);
}

void DualBrooderController::setHeaters(bool desiredState, unsigned long now) {
    bool desiredBooster = settings.boosterEnabled && desiredState;

    if (mainRelay.setStateWithCooldown(desiredState, now, MIN_SWITCH_INTERVAL_MS)) {
        boosterRelay.setState(desiredBooster, now);
    } else if (desiredBooster != boosterRelay.isOn()) {
        boosterRelay.setStateWithCooldown(desiredBooster, now, MIN_SWITCH_INTERVAL_MS);
    }
}

void DualBrooderController::emergencyShutoff() {
    mainRelay.forceOff();
    boosterRelay.forceOff();
    bulbForce = false;
    trackingHeatRise = false;
}

void DualBrooderController::printHelpAndStatus() {
    Serial.println(F("\n================ BROODER MENU & STATUS ================"));
    Serial.print(F("Active Storage : ")); Serial.println(activeStorage->getName());
    Serial.print(F("Control Mode   : ")); Serial.println(bulbForce ? F("FORCED ON (Ignoring Temp)") : F("AUTO (Temp Controlled)"));
    Serial.print(F("Chick Week     : Week ")); Serial.print(settings.chickWeek);
    Serial.print(F(" (Target: ")); Serial.print(targetOnTemp, 1);
    Serial.print(F("C - ")); Serial.print(targetOffTemp, 1); Serial.println(F("C)"));
    Serial.print(F("Booster Mode   : ")); Serial.println(settings.boosterEnabled ? F("ON (Large Box - Synced)") : F("OFF (Small Box)"));
    Serial.print(F("Buzzer Audio   : ")); Serial.println(buzzer.isMuted() ? F("MUTED") : F("ACTIVE"));
    Serial.println(F("-------------------------------------------------------"));
    Serial.println(F("Commands (type and press Enter):"));
    Serial.println(F("  F1 / F0   -> Force BOTH bulbs ON (F1) or Normal Auto (F0)"));
    Serial.println(F("  B1 / B0   -> Booster Bulb ON (B1) or OFF (B0)"));
    Serial.println(F("  W1 .. W4  -> Set Chick Age Week (W1=35C, W2=32C, W3=29C, W4=26C)"));
    Serial.println(F("  E1 / E0   -> Turn EEPROM ON (E1) or OFF / RAM only (E0)"));
    Serial.println(F("  M1 / M0   -> Mute Buzzer (M1) or Unmute Buzzer (M0)"));
    Serial.println(F("  R         -> Reset locked sensor/thermal fault"));
    Serial.println(F("  H or ?    -> Show this menu"));
    Serial.println(F("=======================================================\n"));
}

void DualBrooderController::handleSerialCommands() {
    if (!Serial.available()) return;

    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    cmd.toUpperCase();
    if (cmd.length() == 0) return;

    unsigned long now = millis();
    bool settingChanged = false;
    char prefix = cmd.charAt(0);
    char arg    = (cmd.length() == 2) ? cmd.charAt(1) : '\0';

    switch (prefix) {
        case 'F':
            if (arg == '1') {
                bulbForce = true;
                if (!systemLockedFault) {
                    forceBothBulbsOn(now);
                }
                buzzer.playAck();
                Serial.println(F("[CMD] FORCE MODE ON: Both bulbs locked ON (ignoring temp)."));
            } else if (arg == '0') {
                bulbForce = false;
                mainRelay.forceOff();
                boosterRelay.forceOff();
                mainRelay.resetCooldown(now, MIN_SWITCH_INTERVAL_MS);
                boosterRelay.resetCooldown(now, MIN_SWITCH_INTERVAL_MS);
                lastSensorReadTime = now - SENSOR_READ_INTERVAL_MS;
                buzzer.playAck();
                Serial.println(F("[CMD] FORCE MODE OFF: Resuming normal temperature control."));
            } else {
                buzzer.playError();
                Serial.println(F("[ERR] Invalid Force command. Use F1 or F0."));
            }
            break;

        case 'E':
            if (arg == '1') {
                eepromEnabled = true;
                EEPROM.update(ADDR_EEPROM_FLAG, FLAG_ON);
                activeStorage = &eepromStore;
                buzzer.playAck();
                Serial.println(F("[CMD] EEPROM turned ON! Saving current active settings..."));
                activeStorage->save(settings);
            } else if (arg == '0') {
                eepromEnabled = false;
                EEPROM.update(ADDR_EEPROM_FLAG, FLAG_OFF);
                activeStorage = &ramStore;
                buzzer.playAck();
                Serial.println(F("[CMD] EEPROM turned OFF! Switched to RamStorage."));
            } else {
                buzzer.playError();
                Serial.println(F("[ERR] Invalid EEPROM command. Use E1 or E0."));
            }
            break;

        case 'B':
            if (arg == '1') {
                if (!settings.boosterEnabled) {
                    settings.boosterEnabled = true;
                    settingChanged = true;
                    if (mainRelay.isOn() && !boosterRelay.isOn()) {
                        boosterRelay.setState(true, now);
                    }
                }
                buzzer.playAck();
                Serial.println(F("[CMD] Booster Mode: ON (Large Box - Synced with Main)"));
            } else if (arg == '0') {
                if (settings.boosterEnabled) {
                    settings.boosterEnabled = false;
                    settingChanged = true;
                }
                if (!bulbForce && boosterRelay.isOn()) {
                    boosterRelay.setState(false, now);
                }
                buzzer.playAck();
                Serial.println(F("[CMD] Booster Mode: OFF (Small Box)"));
            } else {
                buzzer.playError();
                Serial.println(F("[ERR] Invalid Booster command. Use B1 or B0."));
            }
            break;

        case 'W': {
            int wk = arg - '0';
            if (cmd.length() == 2 && wk >= 1 && wk <= 4) {
                if (settings.chickWeek != wk) {
                    settings.chickWeek = wk;
                    applyWeekThresholds();
                    settingChanged = true;
                }
                buzzer.playAck();
                Serial.print(F("[CMD] Chick Age set to Week "));
                Serial.print(settings.chickWeek);
                Serial.print(F(" (Target: "));
                Serial.print(targetOnTemp, 1);
                Serial.print(F("C - "));
                Serial.print(targetOffTemp, 1);
                Serial.println(F("C)"));
            } else {
                buzzer.playError();
                Serial.println(F("[ERR] Invalid week. Send W1, W2, W3, or W4."));
            }
            break;
        }

        case 'M':
            if (arg == '1') {
                buzzer.setMuted(true);
                Serial.println(F("[CMD] Buzzer MUTED."));
            } else if (arg == '0') {
                buzzer.setMuted(false);
                buzzer.playAck();
                Serial.println(F("[CMD] Buzzer UNMUTED."));
            } else {
                buzzer.playError();
                Serial.println(F("[ERR] Invalid Mute command. Use M1 or M0."));
            }
            break;

        case 'R':
            if (cmd.length() == 1) {
                systemLockedFault = false;
                consecutiveBadReads = 0;
                trackingHeatRise = false;
                buzzer.stop();
                buzzer.playAck();
                Serial.println(F("[CMD] Fault reset! Resuming normal operation."));
            } else {
                buzzer.playError();
                Serial.println(F("[ERR] Send 'R' alone to reset fault."));
            }
            break;

        case 'H':
        case '?':
            if (cmd.length() == 1) {
                buzzer.playAck();
                printHelpAndStatus();
            } else {
                buzzer.playError();
                Serial.println(F("[ERR] Send 'H' or '?' for menu."));
            }
            break;

        default:
            buzzer.playError();
            Serial.print(F("[ERR] Unknown command: "));
            Serial.println(cmd);
            printHelpAndStatus();
            break;
    }

    if (settingChanged) {
        activeStorage->save(settings);
    }
}

void DualBrooderController::begin() {
    Serial.begin(115200);
    mainRelay.begin();
    boosterRelay.begin();
    sensor.begin();
    buzzer.begin();
    buzzer.playStartup();

    uint8_t savedFlag = EEPROM.read(ADDR_EEPROM_FLAG);
    if (savedFlag == FLAG_ON) {
        eepromEnabled = true;
        activeStorage = &eepromStore;
    } else if (savedFlag == FLAG_OFF) {
        eepromEnabled = false;
        activeStorage = &ramStore;
    } else {
        eepromEnabled = DEFAULT_USE_EEPROM;
        activeStorage = eepromEnabled ? static_cast<SettingsStorage*>(&eepromStore)
                                      : static_cast<SettingsStorage*>(&ramStore);
    }

    activeStorage->load(settings);
    applyWeekThresholds();

    unsigned long now = millis();
    mainRelay.resetCooldown(now, MIN_SWITCH_INTERVAL_MS);
    boosterRelay.resetCooldown(now, MIN_SWITCH_INTERVAL_MS);
    lastSensorReadTime = now - SENSOR_READ_INTERVAL_MS;

    printHelpAndStatus();
}

void DualBrooderController::logStatus(float temp) {
    Serial.print(F("["));
    Serial.print(eepromEnabled ? F("EEPROM") : F("RAM"));
    Serial.print(F(" | W"));
    Serial.print(settings.chickWeek);
    Serial.print(bulbForce ? F(" | FORCE ON] ") : (settings.boosterEnabled ? F(" | Large] ") : F(" | Small] ")));
    Serial.print(F("Temp: "));
    Serial.print(temp, 1);
    Serial.print(F(" C | Main: "));
    Serial.print(mainRelay.isOn() ? F("ON") : F("OFF"));
    Serial.print(F(" | Booster: "));
    if (bulbForce) {
        Serial.println(F("ON (FORCED)"));
    } else {
        Serial.println(!settings.boosterEnabled ? F("DISABLED") : (boosterRelay.isOn() ? F("ON") : F("OFF")));
    }
}

void DualBrooderController::update() {
    handleSerialCommands();

    unsigned long now = millis();
    if (now - lastSensorReadTime < SENSOR_READ_INTERVAL_MS) {
        return;
    }
    lastSensorReadTime = now;

    if (systemLockedFault) {
        emergencyShutoff();
        buzzer.playAlarmPulse();
        Serial.println(F("[LOCKED FAULT] Heaters OFF. Send 'R' in Serial Monitor to reset."));
        return;
    }

    float temp = sensor.readTemperatureC();

    // Out-of-Range / Disconnected Sensor Failsafe
    if (!sensor.isValid(temp)) {
        consecutiveBadReads++;
        buzzer.playWarning();
        Serial.print(F("[WARN] Bad Temp Reading ("));
        Serial.print(consecutiveBadReads);
        Serial.print(F("/"));
        Serial.print(MAX_BAD_READINGS);
        Serial.print(F("): "));
        Serial.println(temp);

        if (consecutiveBadReads >= MAX_BAD_READINGS) {
            systemLockedFault = true;
            emergencyShutoff();
            buzzer.playAlarmPulse();
            Serial.println(F("[FAULT] Sensor disconnected/invalid! Relays locked OFF."));
        }
        return;
    }
    consecutiveBadReads = 0;

    // Stuck-Sensor / Thermal Runaway Failsafe
    if (mainRelay.isOn() || boosterRelay.isOn()) {
        if (!trackingHeatRise) {
            trackingHeatRise = true;
            heatStartTime = now;
            heatStartTemp = temp;
        } else if (temp - heatStartTemp >= MIN_EXPECTED_TEMP_RISE_C) {
            heatStartTime = now;
            heatStartTemp = temp;
        } else if (now - heatStartTime >= MAX_HEATING_NO_RISE_MS) {
            systemLockedFault = true;
            emergencyShutoff();
            buzzer.playAlarmPulse();
            Serial.println(F("[FAULT] Sensor frozen or bulb dead (no temp rise in 30m)! Locked OFF."));
            return;
        }
    } else {
        trackingHeatRise = false;
    }

    // Heating Control
    if (bulbForce) {
        forceBothBulbsOn(now);
    } else {
        if (temp <= targetOnTemp) {
            setHeaters(true, now);
        } else if (temp >= targetOffTemp) {
            setHeaters(false, now);
        }
    }

    logStatus(temp);
}
