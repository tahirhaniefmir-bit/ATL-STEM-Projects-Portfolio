/*
  Digital Dice – Arduino UNO
  Hardware:
    Push button: D8 to GND (uses internal INPUT_PULLUP)
    Six LEDs: D2 to D7, each through its own 220 ohm resistor to GND

  Display:
    A random value from 1 to 6 is shown by lighting that many LEDs.
  No external libraries required.
*/

const byte buttonPin = 8;
const byte ledPins[6] = {2, 3, 4, 5, 6, 7};

const unsigned long debounceDelay = 35;
bool lastButtonReading = HIGH;
bool stableButtonState = HIGH;
unsigned long lastDebounceTime = 0;

void showDiceValue(byte value) {
  for (byte i = 0; i < 6; i++) {
    digitalWrite(ledPins[i], (i < value) ? HIGH : LOW);
  }
}

void setup() {
  for (byte i = 0; i < 6; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }

  pinMode(buttonPin, INPUT_PULLUP);

  // Seed the pseudo-random generator using a floating analog input.
  randomSeed(analogRead(A0));
}

void loop() {
  bool reading = digitalRead(buttonPin);

  if (reading != lastButtonReading) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != stableButtonState) {
      stableButtonState = reading;

      // INPUT_PULLUP means LOW is pressed.
      if (stableButtonState == LOW) {
        byte diceValue = random(1, 7); // 1 through 6 inclusive
        showDiceValue(diceValue);
      }
    }
  }

  lastButtonReading = reading;
}
