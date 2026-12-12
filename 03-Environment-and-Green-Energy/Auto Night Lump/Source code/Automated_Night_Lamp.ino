/*
  Automated Night Lamp
  Arduino UNO + LDR + 10k resistor + 5V relay module + LED + 220R resistor

  LDR divider:
    Arduino 5V -> LDR -> A0 -> 10k resistor -> GND

  Relay module:
    VCC -> 5V
    GND -> GND
    IN  -> D8

  LOW-VOLTAGE LED LOAD through relay contacts:
    External DC supply (+) -> COM
    NO -> 220R resistor -> LED anode (+)
    LED cathode (-) -> External DC supply (-)

  Safety:
    This example is for a low-voltage DC LED load only.
    Do not connect household AC mains to a breadboard or exposed contacts.
    Use a qualified electrician and properly enclosed/rated equipment for mains.

  The example assumes a common active-LOW relay module.
  For an active-HIGH module, set RELAY_ACTIVE_LEVEL to HIGH.
*/

const byte LDR_PIN = A0;
const byte RELAY_PIN = 8;

const byte RELAY_ACTIVE_LEVEL = LOW;
const byte RELAY_INACTIVE_LEVEL =
    (RELAY_ACTIVE_LEVEL == LOW) ? HIGH : LOW;

// Example thresholds; calibrate from Serial Monitor readings.
const int DARK_THRESHOLD = 400;    // Turn lamp ON below this value.
const int BRIGHT_THRESHOLD = 550;  // Turn lamp OFF above this value.

bool lampIsOn = false;

void setLamp(bool turnOn) {
  lampIsOn = turnOn;
  digitalWrite(RELAY_PIN,
               turnOn ? RELAY_ACTIVE_LEVEL : RELAY_INACTIVE_LEVEL);
}

void setup() {
  Serial.begin(9600);

  // Set inactive level before enabling relay output.
  digitalWrite(RELAY_PIN, RELAY_INACTIVE_LEVEL);
  pinMode(RELAY_PIN, OUTPUT);
  setLamp(false);

  Serial.println(F("Automated Night Lamp ready."));
}

void loop() {
  int lightLevel = analogRead(LDR_PIN);

  // Hysteresis avoids rapid relay switching around one threshold.
  if (!lampIsOn && lightLevel < DARK_THRESHOLD) {
    setLamp(true);
  } else if (lampIsOn && lightLevel > BRIGHT_THRESHOLD) {
    setLamp(false);
  }

  Serial.print(F("LDR value: "));
  Serial.print(lightLevel);
  Serial.print(F(" | Lamp: "));
  Serial.println(lampIsOn ? F("ON") : F("OFF"));

  delay(250);
}
