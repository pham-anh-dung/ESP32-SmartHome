#pragma once

#include <Arduino.h>

// ================= SYSTEM & SERIAL =================
constexpr unsigned long SERIAL_BAUD = 115200;

// ================= I2C BUS & ADDRESSES =================
constexpr uint8_t I2C_SDA_PIN     = 21;
constexpr uint8_t I2C_SCL_PIN     = 22;
constexpr uint8_t OLED_I2C_ADDR   = 0x3C;
constexpr uint8_t BH1750_I2C_ADDR = 0x23;

// ================= OLED DISPLAY =================
constexpr uint8_t SCREEN_WIDTH  = 128;
constexpr uint8_t SCREEN_HEIGHT = 64;
constexpr int8_t  OLED_RESET    = -1;

// ================= GPIO PINOUT =================
#define DHTPIN          4
#define DHTTYPE         DHT11

constexpr uint8_t PIR_PIN         = 27;
constexpr uint8_t BUZZER_PIN      = 18;
constexpr uint8_t LED_BUILTIN_PIN = 2;
constexpr uint8_t LED_PIN         = 13;
constexpr uint8_t BOOT_BTN_PIN = 0;

// ================= ALERT THRESHOLDS =================
constexpr float TEMP_MIN_THRESHOLD  = 20.0f;
constexpr float HUMID_MAX_THRESHOLD = 75.0f;
constexpr float LUX_THRESHOLD       = 50.0f;
constexpr float LUX_WARM_THRESHOLD  = 300.0f;

// ================= TASK INTERVALS (ms) =================
constexpr unsigned long DHT_INTERVAL = 2000;
constexpr unsigned long LUX_INTERVAL = 1000;
constexpr unsigned long DISPLAY_INTERVAL = 200;

constexpr unsigned long DEBOUNCE_DELAY_MS = 50;
constexpr unsigned long BUZZER_ON_MS      = 200;
constexpr unsigned long BUZZER_OFF_MS     = 300;