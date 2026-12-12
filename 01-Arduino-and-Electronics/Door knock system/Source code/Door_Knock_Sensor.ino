/*
  Door Knock Sensor
  Arduino UNO + SW-420 Vibration Sensor + Active Buzzer

  Wiring:
    SW-420 VCC -> Arduino 5V
    SW-420 GND -> Arduino GND
    SW-420 DO  -> Arduino D2

    Active buzzer (+) -> Arduino D8
    Active buzzer (-) -> Arduino GND

  No external library is required.

  Most SW-420 modules assert DO LOW when vibration is detected.
  If your module asserts HIGH instead, change SENSOR_ACTIVE_STATE to HIGH.

  IMPORTANT:
  Use a low-current 5 V active buzzer within the Arduino pin's
  safe current limit. Use a transistor driver for higher-current buzzers.
*/

const byte SENSOR_PIN = 2;
const byte BUZZER_PIN = 8;

const byte SENSOR_ACTIVE_STATE = LOW;  // Change to HIGH if your module requires it.
const unsigned long BUZZER_DURATION_MS = 250;
const unsigned long COOLDOWN_MS = 700;

unsigned long lastAlertTime = 0;
unsigned long buzzerOffTime = 0;
bool buzzerIsOn = false;

void setup() {
  pinMode(SENSOR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // Optional serial output for testing.
  Serial.begin(9600);
  Serial.println("Door Knock Sensor ready.");
}

void loop() {
  const unsigned long now = millis();
  const bool knockDetected = (digitalRead(SENSOR_PIN) == SENSOR_ACTIVE_STATE);

  // Start a short buzzer alert when a knock is detected and cooldown has passed.
  if (knockDetected && !buzzerIsOn && (now - lastAlertTime >= COOLDOWN_MS)) {
    digitalWrite(BUZZER_PIN, HIGH);
    buzzerIsOn = true;
    buzzerOffTime = now + BUZZER_DURATION_MS;
    lastAlertTime = now;
    Serial.println("Knock detected!");
  }

  // Turn the buzzer off without blocking sensor monitoring.
  if (buzzerIsOn && (long)(now - buzzerOffTime) >= 0) {
    digitalWrite(BUZZER_PIN, LOW);
    buzzerIsOn = false;
  }
}
