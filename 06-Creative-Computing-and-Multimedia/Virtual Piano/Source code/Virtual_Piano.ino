/*
  Virtual Piano – Arduino UNO
  Five push buttons play five notes through a passive piezo buzzer.

  Button wiring:
    One side of each normally-open button -> +5V
    Other side -> Arduino input pin
    10 kΩ resistor from each input pin -> GND (external pull-down)

  Buzzer:
    Positive/signal -> D8
    Negative -> GND

  No external libraries required.
*/

const byte buttonPins[5] = {2, 3, 4, 5, 6};
const byte buzzerPin = 8;

// C4, D4, E4, F4, G4
const unsigned int notes[5] = {262, 294, 330, 349, 392};

void setup() {
  for (byte i = 0; i < 5; i++) {
    pinMode(buttonPins[i], INPUT); // External 10 kΩ pull-down resistors
  }

  pinMode(buzzerPin, OUTPUT);
  noTone(buzzerPin);
}

void loop() {
  int selectedNote = -1;

  // First pressed key in the array has priority.
  for (byte i = 0; i < 5; i++) {
    if (digitalRead(buttonPins[i]) == HIGH) {
      selectedNote = i;
      break;
    }
  }

  if (selectedNote >= 0) {
    tone(buzzerPin, notes[selectedNote]);
  } else {
    noTone(buzzerPin);
  }

  delay(5); // Small scan interval
}
