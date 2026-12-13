#include <Arduino.h>
#include <Wire.h>
#include "config.h"
#include "sensor_manager.h"
#include "display_ui.h"

SensorData sensors;

void setup() {
  Serial.begin(SERIAL_BAUD);

  // Mo bus I2C 1 lan duy nhat cho ca OLED va BH1750
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  pinMode(LED_BUILTIN_PIN, OUTPUT);
  digitalWrite(LED_BUILTIN_PIN, LOW);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  if (!displayInit()) {
    for (;;);
  }

  sensorInit();
}

void loop() {
  sensorUpdate(sensors);

  if (sensors.motionEvent) {
    digitalWrite(LED_BUILTIN_PIN, sensors.motion ? HIGH : LOW);
    if (sensors.motion) {
      Serial.printf("[%lus] >>> PHAT HIEN CHUYEN DONG! (HIGH)\n", millis() / 1000);
    } else {
      Serial.printf("[%lus] Khong con chuyen dong (LOW)\n", millis() / 1000);
    }
  }

  bool envWarning = (sensors.temperature < TEMP_MIN_THRESHOLD) ||
                    (sensors.humidity > HUMID_MAX_THRESHOLD);
  digitalWrite(BUZZER_PIN, (envWarning || sensors.motion) ? HIGH : LOW);
  digitalWrite(LED_PIN, (sensors.lux < LUX_THRESHOLD) ? HIGH : LOW);

  displayUpdate(sensors);
}