#include "tasks.h"

QueueHandle_t sensorQueue;
QueueHandle_t alertQueue;
SemaphoreHandle_t buttonSem;
SemaphoreHandle_t serialMutex;

void TaskSensor(void *pvParameters){
  SensorData_t data;
  data.value = 25;
  for(;;){
    data.value = analogRead(SENSOR_PIN);
    data.timestamp = xTaskGetTickCount();
    xQueueSend(sensorQueue, &data, 0);
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

// this is a method that prints what ever comes from the queue
void TaskPrint(void *pvParameters){
  SensorData_t data;
  for(;;) {
    xQueueReceive(sensorQueue, &data, portMAX_DELAY);
    xSemaphoreTake(serialMutex, portMAX_DELAY);
    Serial.print("Value: ");
    Serial.print(data.value);
    Serial.print("\n");
    Serial.print("  Time: ");
    Serial.print(data.timestamp);
    Serial.print("\n");
    xSemaphoreGive(serialMutex);
    if(data.value > THRESHOLD){
      xQueueSend(alertQueue, &data, 0);
    }
  }
}

void TaskAlert(void *pvParameters) {
  SensorData_t data;
  for(;;){
    xQueueReceive(alertQueue, &data, portMAX_DELAY);
    digitalWrite(LED_BUILTIN, HIGH);
    xSemaphoreTake(serialMutex, portMAX_DELAY);
    Serial.print("ALERT! Value: ");
    Serial.println(data.value);
    xSemaphoreGive(serialMutex);
    vTaskDelay(200 / portTICK_PERIOD_MS);
    digitalWrite(LED_BUILTIN, LOW);
  }
}

void buttonISR() {
  BaseType_t woken = pdFALSE;
  xSemaphoreGiveFromISR(buttonSem, &woken);
  portYIELD_FROM_ISR(woken);
}

void TaskButton(void *pvParameters) {
  for(;;) {
    xSemaphoreTake(buttonSem, portMAX_DELAY);
    xSemaphoreTake(serialMutex, portMAX_DELAY);
    Serial.println("Button pressed!");
    xSemaphoreGive(serialMutex);
    // debounce
    vTaskDelay(200 / portTICK_PERIOD_MS);
    xSemaphoreTake(buttonSem, 0);
  }
}
