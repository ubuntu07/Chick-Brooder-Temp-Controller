#pragma once
#include <Arduino.h>

class BuzzerController {
private:
    uint8_t pin;
    bool muted = false;

public:
    explicit BuzzerController(uint8_t buzzerPin);

    void begin();
    void setMuted(bool muteState);
    bool isMuted() const;

    void playStartup();
    void playAck();
    void playError();
    void playWarning();
    void playAlarmPulse();
    void stop();
};
