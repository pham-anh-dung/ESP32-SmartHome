#pragma once

#include <Arduino.h>

struct SensorData {
  float temperature = 25.0f;
  float humidity    = 50.0f;
  float lux         = 100.0f;
  bool  motion      = false; // Trang thai hien tai cua PIR (HIGH = true)
  bool  motionEvent = false; // Chi true dung 1 vong loop khi PIR vua doi trang thai
};

void sensorInit();
void sensorUpdate(SensorData &data);