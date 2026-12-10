#include <STM32FreeRTOS.h>
#include "tasks.h"

void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  sensorQueue = xQueueCreate(5, sizeof(SensorData_t));
  alertQueue = xQueueCreate(5, sizeof(SensorData_t));
  buttonSem = xSemaphoreCreateBinary();
  serialMutex = xSemaphoreCreateMutex();
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), buttonISR, FALLING);
  xTaskCreate(TaskSensor, "Sensor", 128, NULL, 1, NULL);
  xTaskCreate(TaskPrint, "Print", 128, NULL, 3,  NULL);
  xTaskCreate(TaskAlert, "Alert", 128, NULL, 2, NULL);
  xTaskCreate(TaskButton, "Button", 128, NULL, 4, NULL);
  vTaskStartScheduler();
}

void loop() {}
