void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial.println("Hello, STM32!");
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(A0, INPUT_PULLUP);
}

void loop() {
  // put your main code here, to run repeatedly:
  if(digitalRead(A0) == LOW) {
    digitalWrite(LED_BUILTIN, HIGH);
    Serial.println("Pressed");
  }
  else{
    digitalWrite(LED_BUILTIN, LOW);
  }
}
