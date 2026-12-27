#pragma once
#include <Arduino.h>
#include <DHT.h>

class TempSensor {
private:
    DHT dht;
    float minValidC;
    float maxValidC;

public:
    TempSensor(uint8_t pin, uint8_t type, float minC, float maxC);

    void begin();
    float readTemperatureC();
    bool isValid(float tempC) const;
};
