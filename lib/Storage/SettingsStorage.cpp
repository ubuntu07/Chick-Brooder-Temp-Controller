#include "SettingsStorage.h"
#include "Config.h"
#include <EEPROM.h>

// =========================================================================
// RAM STORAGE
// =========================================================================
void RamStorage::load(BrooderSettings& settings) {
    settings.boosterEnabled = DEFAULT_BOOSTER_ENABLED;
    settings.chickWeek = DEFAULT_CHICK_WEEK;
    Serial.println(F("[STORAGE] Loaded defaults into Local RAM."));
}

void RamStorage::save(const BrooderSettings& settings) {
    (void)settings;
    Serial.println(F("[STORAGE] Updated in Local RAM only (EEPROM is OFF)."));
}

const char* RamStorage::getName() const {
    return "RAM (Volatile)";
}

// =========================================================================
// WEAR-LEVELED EEPROM STORAGE
// =========================================================================
int EepromStorage::totalSlots() const {
    return (EEPROM.length() - START_ADDR) / sizeof(EepromRecord);
}

int EepromStorage::slotAddress(int slotIndex) const {
    return START_ADDR + (slotIndex * sizeof(EepromRecord));
}

bool EepromStorage::isNewerSequence(uint8_t candidate, uint8_t reference) const {
    return static_cast<int8_t>(candidate - reference) > 0;
}

void EepromStorage::load(BrooderSettings& settings) {
    int slots = totalSlots();
    int newestAddr = -1;
    uint8_t newestSeq = 0;

    for (int i = 0; i < slots; i++) {
        int addr = slotAddress(i);
        EepromRecord rec;
        EEPROM.get(addr, rec);

        if (rec.marker == RECORD_MARKER && rec.data.chickWeek >= 1 && rec.data.chickWeek <= 4) {
            if (newestAddr == -1 || isNewerSequence(rec.sequence, newestSeq)) {
                newestAddr = addr;
                newestSeq = rec.sequence;
                settings = rec.data;
            }
        }
    }

    if (newestAddr != -1) {
        currentSlotAddr = newestAddr;
        currentSeq = newestSeq;
        Serial.print(F("[STORAGE] Loaded from EEPROM slot @0x"));
        Serial.println(currentSlotAddr, HEX);
    } else {
        settings.boosterEnabled = DEFAULT_BOOSTER_ENABLED;
        settings.chickWeek = DEFAULT_CHICK_WEEK;
        currentSlotAddr = START_ADDR;
        currentSeq = 1;

        EepromRecord initRec = { RECORD_MARKER, currentSeq, settings };
        EEPROM.put(currentSlotAddr, initRec);
        Serial.println(F("[STORAGE] Initialized wear-leveled EEPROM."));
    }
}

void EepromStorage::save(const BrooderSettings& settings) {
    if (currentSlotAddr != -1) {
        EepromRecord existing;
        EEPROM.get(currentSlotAddr, existing);
        if (existing.marker == RECORD_MARKER &&
            existing.data.boosterEnabled == settings.boosterEnabled &&
            existing.data.chickWeek == settings.chickWeek) {
            Serial.println(F("[STORAGE] No changes detected; skipped EEPROM write."));
            return;
        }
    }

    int slots = totalSlots();
    int nextIndex = 0;
    if (currentSlotAddr != -1) {
        int currentIndex = (currentSlotAddr - START_ADDR) / sizeof(EepromRecord);
        nextIndex = (currentIndex + 1) % slots;
    }

    currentSlotAddr = slotAddress(nextIndex);
    currentSeq++;
    if (currentSeq == 0xFF) currentSeq = 0;

    EepromRecord newRec = { RECORD_MARKER, currentSeq, settings };
    EEPROM.put(currentSlotAddr, newRec);

    Serial.print(F("[STORAGE] Wear-leveled save to EEPROM slot @0x"));
    Serial.println(currentSlotAddr, HEX);
}

const char* EepromStorage::getName() const {
    return "EEPROM (Wear-Leveled)";
}
