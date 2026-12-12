/*
  Smart Refrigerator Alert System
  Board: Arduino Uno
  Components: Normally-open magnetic reed switch, magnet, active buzzer

  Wiring:
    Reed switch terminal 1 -> D2
    Reed switch terminal 2 -> GND
    Buzzer (+)             -> D8
    Buzzer (-)             -> GND

  Assumption:
    A normally-open bare reed switch is used.
    Magnet near switch (door closed) = contact closed = D2 LOW.
    Magnet away (door open) = contact open = D2 HIGH.
*/

const byte REED_PIN = 2;
const byte BUZZER_PIN = 8;

const unsigned long ALERT_DELAY_MS = 10000UL; // 10 seconds
const unsigned long DEBOUNCE_MS = 50UL;

bool doorIsOpen = false;
bool lastRawDoorOpen = false;
bool stableDoorOpen = false;
bool alertActive = false;

unsigned long lastDebounceTime = 0;
unsigned long doorOpenedAt = 0;

void setup() {
  pinMode(REED_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);
  Serial.begin(9600);

  Serial.println(F("Smart Refrigerator Alert System"));
  Serial.println(F("Waiting for door status..."));
}

void loop() {
  // With INPUT_PULLUP and a normally-open reed switch:
  // HIGH = magnet away / door open; LOW = magnet near / door closed.
  bool rawDoorOpen = (digitalRead(REED_PIN) == HIGH);

  // Debounce the reed switch.
  if (rawDoorOpen != lastRawDoorOpen) {
    lastDebounceTime = millis();
    lastRawDoorOpen = rawDoorOpen;
  }

  if (millis() - lastDebounceTime >= DEBOUNCE_MS) {
    if (rawDoorOpen != stableDoorOpen) {
      stableDoorOpen = rawDoorOpen;

      if (stableDoorOpen) {
        doorOpenedAt = millis();
        alertActive = false;
        Serial.println(F("Door OPEN"));
      } else {
        alertActive = false;
        digitalWrite(BUZZER_PIN, LOW);
        Serial.println(F("Door CLOSED - buzzer OFF"));
      }
    }
  }

  // Sound the buzzer if the door stays open beyond the delay.
  if (stableDoorOpen &&
      !alertActive &&
      millis() - doorOpenedAt >= ALERT_DELAY_MS) {
    alertActive = true;
    digitalWrite(BUZZER_PIN, HIGH);
    Serial.println(F("WARNING: Refrigerator door left open!"));
  }

  // Keep buzzer on while the door remains open after the alert delay.
  if (!stableDoorOpen) {
    digitalWrite(BUZZER_PIN, LOW);
  }
}
