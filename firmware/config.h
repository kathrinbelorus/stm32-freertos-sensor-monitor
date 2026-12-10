#pragma once
#include <Arduino.h>

#define BUTTON_PIN A0
#define SENSOR_PIN A1
#define THRESHOLD  700

typedef struct {
  int value;
  uint32_t timestamp;
} SensorData_t;
