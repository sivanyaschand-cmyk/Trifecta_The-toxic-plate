const int buzzer = 23;

void setup() {
  pinMode(buzzer, OUTPUT);
  digitalWrite(buzzer, LOW);
  Serial.begin(115200);
}

void loop() {
  if (Serial.available()) {
    char command = Serial.read();

    if (command == '1') {
      digitalWrite(buzzer, HIGH);
    }

    if (command == '0') {
      digitalWrite(buzzer, LOW);
    }
  }
}