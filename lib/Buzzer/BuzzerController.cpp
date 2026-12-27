#include "BuzzerController.h"

BuzzerController::BuzzerController(uint8_t buzzerPin) : pin(buzzerPin) {}

void BuzzerController::begin() {
    pinMode(pin, OUTPUT);
    noTone(pin);
}

void BuzzerController::setMuted(bool muteState) {
    muted = muteState;
    if (muted) {
        noTone(pin);
    }
}

bool BuzzerController::isMuted() const {
    return muted;
}

void BuzzerController::playStartup() {
    if (muted) return;
    tone(pin, 1000, 100);
    delay(130);
    tone(pin, 1500, 150);
}

void BuzzerController::playAck() {
    if (muted) return;
    tone(pin, 2000, 120);
}

void BuzzerController::playError() {
    if (muted) return;
    tone(pin, 400, 300);
}

void BuzzerController::playWarning() {
    if (muted) return;
    tone(pin, 800, 150);
}

void BuzzerController::playAlarmPulse() {
    if (muted) return;
    tone(pin, 1500, 500);
}

void BuzzerController::stop() {
    noTone(pin);
}
