#include "TempSensor.h"

TempSensor::TempSensor(uint8_t pin, uint8_t type, float minC, float maxC)
    : dht(pin, type), minValidC(minC), maxValidC(maxC) {}

void TempSensor::begin() {
    dht.begin();
}

float TempSensor::readTemperatureC() {
    return dht.readTemperature();
}

bool TempSensor::isValid(float tempC) const {
    return !isnan(tempC) && tempC >= minValidC && tempC <= maxValidC;
}
