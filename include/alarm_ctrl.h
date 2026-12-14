#pragma once

#include <Arduino.h>
#include "sensor_manager.h"

enum class AlarmState : uint8_t {
  NORMAL,
  ALARMING,
  MUTED
};

void alarmInit();
AlarmState alarmUpdate(const SensorData &data);