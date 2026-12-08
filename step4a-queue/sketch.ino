#include <STM32FreeRTOS.h>

QueueHandle_t sensorQueue;

// this is a method that sends to queue random numbers
void TaskSensor(void *pvParameter){
  int value = 25;
  for(;;){
    xQueueSend(sensorQueue, &value, 0);
    value++;
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

// this is a method that prints what ever comes from the queue
void TaskPrint(void *pvParameters){
  int value;
  for(;;) {
    xQueueReceive(sensorQueue, &value, portMAX_DELAY);
    Serial.println(value);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  sensorQueue = xQueueCreate(5, sizeof(int));
  xTaskCreate(TaskSensor, "Sensor", 128, NULL, 1, NULL);
  xTaskCreate(TaskPrint, "Print", 128, NULL, 3,  NULL);
  vTaskStartScheduler();
}

void loop() {}
