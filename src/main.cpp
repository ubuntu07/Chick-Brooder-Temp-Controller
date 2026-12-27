#include <Arduino.h>
#include "Config.h"
#include "SettingsStorage.h"
#include "BrooderController.h"

RamStorage ramStorage;
EepromStorage eepromStorage;
DualBrooderController brooder(DHT_PIN, DHT_TYPE, RELAY_1_PIN, RELAY_2_PIN, ramStorage, eepromStorage);

void setup() {
    brooder.begin();
}

void loop() {
    brooder.update();
}
