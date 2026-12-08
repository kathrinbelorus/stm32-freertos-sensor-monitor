#include <STM32FreeRTOS.h>

void TaskBlink(void *pvParameters) {
  for (;;) {
    digitalWrite(LED_BUILTIN, HIGH);
    vTaskDelay(pdMS_TO_TICKS(500));
    digitalWrite(LED_BUILTIN, LOW);
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void TaskPrint(void *pvParameters){
  for(;;) {
    Serial.println("Hello from task 2!");
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  xTaskCreate(TaskBlink, "Blink", 128, NULL, 1, NULL);
  xTaskCreate(TaskPrint, "Print", 128, NULL, 1,  NULL);
  vTaskStartScheduler();
}

void loop() {}
