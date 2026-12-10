#include <STM32FreeRTOS.h>

#define THRESHOLD 700

QueueHandle_t sensorQueue;
QueueHandle_t alertQueue;
SemaphoreHandle_t buttonSem;
SemaphoreHandle_t serialMutex;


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

void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  sensorQueue = xQueueCreate(5, sizeof(SensorData_t));
  alertQueue = xQueueCreate(5, sizeof(SensorData_t));
  buttonSem = xSemaphoreCreateBinary();
  serialMutex = xSemaphoreCreateMutex();
  pinMode(A0, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(A0), buttonISR, FALLING);
  xTaskCreate(TaskSensor, "Sensor", 128, NULL, 1, NULL);
  xTaskCreate(TaskPrint, "Print", 128, NULL, 3,  NULL);
  xTaskCreate(TaskAlert, "Alert", 128, NULL, 2, NULL);
  xTaskCreate(TaskButton, "Button", 128, NULL, 4, NULL);
  vTaskStartScheduler();
}

void loop() {}
