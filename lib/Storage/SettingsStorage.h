#pragma once
#include "Config.h"

// Base Interface Class
class SettingsStorage {
public:
    virtual void load(BrooderSettings& settings) = 0;
    virtual void save(const BrooderSettings& settings) = 0;
    virtual const char* getName() const = 0;
    virtual ~SettingsStorage() {}
};

// Class A: Volatile RAM Storage
class RamStorage : public SettingsStorage {
public:
    void load(BrooderSettings& settings) override;
    void save(const BrooderSettings& settings) override;
    const char* getName() const override;
};

// Class B: Circular Wear-Leveled EEPROM Storage
class EepromStorage : public SettingsStorage {
private:
    static constexpr uint8_t RECORD_MARKER = 0xA5;
    static constexpr int START_ADDR = 1; // Address 0 is reserved for E1/E0 mode flag

    struct EepromRecord {
        uint8_t marker;
        uint8_t sequence;
        BrooderSettings data;
    };

    int currentSlotAddr = -1;
    uint8_t currentSeq = 0;

    int totalSlots() const;
    int slotAddress(int slotIndex) const;
    bool isNewerSequence(uint8_t candidate, uint8_t reference) const;

public:
    void load(BrooderSettings& settings) override;
    void save(const BrooderSettings& settings) override;
    const char* getName() const override;
};
