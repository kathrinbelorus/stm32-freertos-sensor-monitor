#include <STM32FreeRTOS.h>

#define THRESHOLD 700

QueueHandle_t sensorQueue;
QueueHandle_t alertQueue;


typedef struct {
  int value;
  uint32_t timestamp;
} SensorData_t;

// this is a method that sends to queue random numbers
void TaskSensor(void *pvParameter){
  SensorData_t data;
  data.value = 25;
  for(;;){
    data.value = analogRead(A1);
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
    Serial.print("Value: ");
    Serial.print(data.value);
    Serial.print("\n");
    Serial.print("  Time: ");
    Serial.print(data.timestamp);
    Serial.print("\n");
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
    Serial.print("ALERT! Value: ");
    Serial.println(data.value);
    vTaskDelay(200 / portTICK_PERIOD_MS);
    digitalWrite(LED_BUILTIN, LOW);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  sensorQueue = xQueueCreate(5, sizeof(SensorData_t));
  alertQueue = xQueueCreate(5, sizeof(SensorData_t));
  xTaskCreate(TaskSensor, "Sensor", 128, NULL, 1, NULL);
  xTaskCreate(TaskPrint, "Print", 128, NULL, 3,  NULL);
  xTaskCreate(TaskAlert, "Alert", 128, NULL, 2, NULL);
  vTaskStartScheduler();
}

void loop() {}
