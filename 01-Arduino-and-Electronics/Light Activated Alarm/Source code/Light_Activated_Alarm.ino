/*
  Project: Light-Activated Alarm
  Board: Arduino UNO
  Sensor: LDR + 10 kOhm resistor (voltage divider)
  Output: Active buzzer

  Wiring:
    LDR leg 1             -> 5V
    LDR leg 2             -> A0 and one end of 10k resistor
    Other end of 10k      -> GND
    Buzzer positive (+)   -> D8
    Buzzer negative (-)   -> GND

  Increase LIGHT_THRESHOLD if the alarm triggers too easily.
*/

const int LDR_PIN = A0;
const int BUZZER_PIN = 8;
const int LIGHT_THRESHOLD = 600;  // Adjust after checking Serial Monitor

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  Serial.begin(9600);
  Serial.println("Light-Activated Alarm Ready");
}

void loop() {
  int lightValue = analogRead(LDR_PIN);

  Serial.print("LDR Reading: ");
  Serial.print(lightValue);

  if (lightValue > LIGHT_THRESHOLD) {
    digitalWrite(BUZZER_PIN, HIGH);
    Serial.println(" | Bright light detected - ALARM ON");
  } else {
    digitalWrite(BUZZER_PIN, LOW);
    Serial.println(" | Low light - ALARM OFF");
  }

  delay(200);
}
