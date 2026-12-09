# ESP32 Smart Home Firmware

Modular-oriented Smart Home firmware built on **ESP32 DevKit V1** using **PlatformIO (C++ / Arduino framework)**. The system monitors ambient temperature, humidity, light intensity, and human motion in real time, providing automated lighting control, local OLED status display, and acoustic/visual alerts.

## Features (v1.0)
- **Non-blocking Sensor Polling:** Independent `millis()` timers for DHT11 (2s) and BH1750 (1s) without blocking the main loop.
- **Sensor Fault Tolerance:** Validates DHT11 readings (`isnan()`) and BH1750 I2C returns (`>= 0`), retaining the last valid measurement on transient read errors.
- **Automated Lighting Control:** Automatically toggles the lighting LED when ambient brightness drops below `50 lx` and classifies light levels on the OLED.
- **Motion & Environmental Alerting:** Activates the buzzer on abnormal temperature (`< 20°C`), high humidity (`> 75%`), or PIR motion detection, with edge-triggered Serial event logging.

## Hardware & Pinout

| Module / Component | Interface | ESP32 GPIO | Notes |
| :--- | :--- | :--- | :--- |
| **DHT11** (Temp & Humidity) | Single-Wire | `GPIO 4` | Data pin |
| **BH1750** (Light Sensor) | I2C | `SDA: 21`, `SCL: 22` | I2C Addr: `0x23` |
| **SSD1306 OLED** (128x64) | I2C | `SDA: 21`, `SCL: 22` | I2C Addr: `0x3C` (Shared bus) |
| **HC-SR501** (PIR Motion) | Digital Input | `GPIO 27` | Output signal |
| **Active Buzzer** | Digital Output | `GPIO 18` | Environment / motion alarm |
| **Lighting LED** | Digital Output | `GPIO 13` | Auto ON when `< 50 lx` (220Ω–330Ω series resistor) |
| **Status LED (Onboard)** | Digital Output | `GPIO 2` | Mirrors PIR motion state |

## Build & Upload (PlatformIO)
1. Clone this repository and open the folder in **VS Code** with the **PlatformIO IDE** extension installed.
2. Connect the ESP32 DevKit V1 via USB.
3. Build and upload using the PlatformIO toolbar or terminal:
   ```bash
   pio run --target upload
   pio device monitor -b 115200
   ```

## Development Roadmap
- [x] **v1.0:** Basic multi-sensor integration, I2C bus sharing, non-blocking `millis()` polling, error filtering, and OLED UI.
- [ ] **v2.0:** Modular architecture (`config`, `sensor_manager`, `display_ui`, `alarm_ctrl`), external interrupt (ISR) for PIR, Finite State Machine (FSM), and FreeRTOS task separation with I2C Mutex.
- [ ] **v3.0:** Wi-Fi WebServer dashboard, NVS dynamic threshold configuration, and Watchdog Timer protection.