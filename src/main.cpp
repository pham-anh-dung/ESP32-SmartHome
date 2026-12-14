#include <Arduino.h>
#include <Wire.h>
#include "config.h"
#include "sensor_manager.h"
#include "alarm_ctrl.h"
#include "display_ui.h"

SensorData sensors;

void setup() {
  Serial.begin(SERIAL_BAUD);
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

  if (!displayInit()) {
    for (;;);
  }

  sensorInit();
  alarmInit();
}

void loop() {
  sensorUpdate(sensors);
  AlarmState alarmState = alarmUpdate(sensors);
  displayUpdate(sensors, alarmState);
}