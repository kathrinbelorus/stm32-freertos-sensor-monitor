// Step 1: Blink the user LED (LD4) on STM32 Nucleo-C031C6 in Wokwi
void setup() {
  Serial.begin(115200);
  Serial.println("Hello, STM32!");
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_BUILTIN, HIGH);
  delay(500);
  digitalWrite(LED_BUILTIN, LOW);
  delay(500);
}
