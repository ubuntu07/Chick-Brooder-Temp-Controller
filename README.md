# Chick Brooder Temperature Controller

![Board](https://shields.io)
![Framework](https://shields.io)
![PlatformIO](https://shields.io)
![Wokwi](https://shields.io)

An automated dual-bulb temperature controller for a chick brooder built on **Arduino Uno** using **PlatformIO**. It manages weekly brooding temperature thresholds, controls two 50W ceramic heat bulbs via isolated relays, and persists settings using wear-leveled EEPROM storage.

## Hardware & Wiring
* **Microcontroller:** Arduino Uno R3
* **Temperature Sensor:** DHT11 Temperature & Humidity Sensor
* **Relays:** 2-Channel 5V Optocoupler Relay Module (with external 5V supply via `JD-VCC`)
  * **Relay 1:** Main 50W Ceramic Heat Bulb
  * **Relay 2:** Booster 50W Ceramic Heat Bulb
* **Alarm:** Piezo / Motherboard Buzzer for temperature warnings

| Component | Arduino Uno Pin | Notes |
| :--- | :--- | :--- |
| **DHT11 Sensor (Data)** | `D2` | Reads ambient brooder temperature |
| **Relay 1 (`IN1`)** | `D7` | Main heat bulb + 30s startup pre-heat |
| **Relay 2 (`IN2`)** | `D8` | Booster heat bulb |
| **Buzzer** | `D11` | Audible alert & fault alarm |

## Project Structure
* `include/Config.h` — Pin definitions, temperature thresholds, and timing constants
* `lib/Sensor/` — `TempSensor` wrapper for DHT11 readings
* `lib/Relay/` — `RelayController` for active-low relay switching
* `lib/Buzzer/` — `BuzzerController` for non-blocking alerts
* `lib/Storage/` — `RamStorage` and circular wear-leveled `EepromStorage`
* `lib/Controller/` — `BrooderController` core state machine
* `src/main.cpp` — Hardware initialization and main loop
* `diagram.json` & `wokwi.toml` — Wokwi simulation configuration

## Getting Started
1. Clone this repository:
   ```bash
   git clone https://github.com
