#pragma once

#include "sensor_manager.h"
#include "alarm_ctrl.h"

bool displayInit();
void displayUpdate(const SensorData &data, AlarmState alarmState);