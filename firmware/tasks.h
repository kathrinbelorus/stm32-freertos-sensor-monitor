#pragma once
#include <STM32FreeRTOS.h>
#include "config.h"

extern QueueHandle_t sensorQueue;
extern QueueHandle_t alertQueue;
extern SemaphoreHandle_t buttonSem;
extern SemaphoreHandle_t serialMutex;

void TaskSensor(void *pvParameters);
void TaskPrint(void *pvParameters);
void TaskAlert(void *pvParameters);
void TaskButton(void *pvParameters);
void buttonISR();
