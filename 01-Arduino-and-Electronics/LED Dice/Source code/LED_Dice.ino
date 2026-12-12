/*
  LED Dice - Arduino UNO + MAX7219 8x8 LED Matrix + Push Button

  Wiring:
    MAX7219 VCC  -> Arduino 5V
    MAX7219 GND  -> Arduino GND
    MAX7219 DIN  -> Arduino D11
    MAX7219 CS   -> Arduino D10
    MAX7219 CLK  -> Arduino D13

    Push button between Arduino D2 and GND.

  Library required: LedControl
  Install it from Arduino IDE Library Manager.
*/

#include <LedControl.h>

const byte DIN_PIN = 11;
const byte CLK_PIN = 13;
const byte CS_PIN  = 10;
const byte BUTTON_PIN = 2;

LedControl matrix = LedControl(DIN_PIN, CLK_PIN, CS_PIN, 1);

const byte diceFaces[6][8] = {
  // Face 1
  {
    B00000000,
    B00000000,
    B00000000,
    B00011000,
    B00011000,
    B00000000,
    B00000000,
    B00000000
  },
  // Face 2
  {
    B00000000,
    B00000000,
    B01100000,
    B01100000,
    B00000110,
    B00000110,
    B00000000,
    B00000000
  },
  // Face 3
  {
    B00000000,
    B01100000,
    B01100000,
    B00011000,
    B00011000,
    B00000110,
    B00000110,
    B00000000
  },
  // Face 4
  {
    B00000000,
    B01100110,
    B01100110,
    B00000000,
    B00000000,
    B01100110,
    B01100110,
    B00000000
  },
  // Face 5
  {
    B00000000,
    B01100110,
    B01100110,
    B00011000,
    B00011000,
    B01100110,
    B01100110,
    B00000000
  },
  // Face 6
  {
    B00000000,
    B01100110,
    B01100110,
    B01100110,
    B01100110,
    B01100110,
    B01100110,
    B00000000
  }
};

void showDice(byte number) {
  for (byte row = 0; row < 8; row++) {
    matrix.setRow(0, row, diceFaces[number - 1][row]);
  }
}

void clearDisplay() {
  matrix.clearDisplay(0);
}

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  matrix.shutdown(0, false);
  matrix.setIntensity(0, 8); // Brightness: 0 (min) to 15 (max)
  clearDisplay();

  randomSeed(analogRead(A0));
  showDice(1);
}

void loop() {
  if (digitalRead(BUTTON_PIN) == LOW) {
    delay(25); // Debounce

    if (digitalRead(BUTTON_PIN) == LOW) {
      byte result = random(1, 7);
      showDice(result);

      // Wait for release so one press produces one roll.
      while (digitalRead(BUTTON_PIN) == LOW) {
        delay(10);
      }
      delay(25);
    }
  }
}
