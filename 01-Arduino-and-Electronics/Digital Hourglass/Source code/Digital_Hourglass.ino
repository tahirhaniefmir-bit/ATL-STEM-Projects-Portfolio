/*
  Digital Hourglass - Arduino UNO + MAX7219 + Push Button
  Library: LedControl

  MAX7219: VCC->5V, GND->GND, DIN->D11, CS/LOAD->D10, CLK->D13
  Button: one terminal->D2, other terminal->GND (INPUT_PULLUP)

  Default duration is 60 seconds. For one hour use:
  const unsigned long HOURGLASS_DURATION_MS = 60UL * 60UL * 1000UL;
*/
#include <LedControl.h>

const byte DIN_PIN = 11;
const byte CLK_PIN = 13;
const byte CS_PIN = 10;
const byte BUTTON_PIN = 2;

LedControl matrix(DIN_PIN, CLK_PIN, CS_PIN, 1);

const unsigned long HOURGLASS_DURATION_MS = 60000UL;
const unsigned long FRAME_INTERVAL_MS = 180UL;
const unsigned long DEBOUNCE_MS = 35UL;

bool running = false;
unsigned long startTime = 0;
unsigned long lastFrameTime = 0;
bool lastReading = HIGH;
bool stableButtonState = HIGH;
unsigned long lastDebounceTime = 0;

void clearMatrix() {
  matrix.clearDisplay(0);
}

void drawReady() {
  const byte rows[8] = {
    B11111111, B01111110, B00111100, B00011000,
    B00011000, B00111100, B01111110, B11111111
  };
  for (byte r = 0; r < 8; r++) matrix.setRow(0, r, rows[r]);
}

void drawProgress(float progress) {
  if (progress < 0) progress = 0;
  if (progress > 1) progress = 1;
  clearMatrix();

  // Hourglass outline.
  matrix.setLed(0,0,0,true); matrix.setLed(0,0,7,true);
  matrix.setLed(0,1,1,true); matrix.setLed(0,1,6,true);
  matrix.setLed(0,2,2,true); matrix.setLed(0,2,5,true);
  matrix.setLed(0,3,3,true); matrix.setLed(0,3,4,true);
  matrix.setLed(0,4,3,true); matrix.setLed(0,4,4,true);
  matrix.setLed(0,5,2,true); matrix.setLed(0,5,5,true);
  matrix.setLed(0,6,1,true); matrix.setLed(0,6,6,true);
  matrix.setLed(0,7,0,true); matrix.setLed(0,7,7,true);

  const byte upper[10][2] = {
    {0,1},{0,2},{0,3},{0,4},{0,5},{0,6},{1,2},{1,3},{1,4},{1,5}
  };
  const byte lower[10][2] = {
    {6,3},{6,4},{5,2},{5,3},{5,4},{5,5},{7,1},{7,2},{7,3},{7,4}
  };

  byte upperCount = (byte)((1.0f - progress) * 10.0f + 0.5f);
  byte lowerCount = (byte)(progress * 10.0f + 0.5f);

  for (byte i = 0; i < upperCount; i++)
    matrix.setLed(0, upper[i][0], upper[i][1], true);
  for (byte i = 0; i < lowerCount; i++)
    matrix.setLed(0, lower[i][0], lower[i][1], true);
}

void startHourglass() {
  running = true;
  startTime = millis();
  lastFrameTime = 0;
  drawProgress(0.0f);
}

void checkButton() {
  bool reading = digitalRead(BUTTON_PIN);
  if (reading != lastReading) {
    lastDebounceTime = millis();
    lastReading = reading;
  }

  if (millis() - lastDebounceTime > DEBOUNCE_MS) {
    if (reading != stableButtonState) {
      stableButtonState = reading;
      if (stableButtonState == LOW) startHourglass();
    }
  }
}

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  matrix.shutdown(0, false);
  matrix.setIntensity(0, 5); // 0=min, 15=max
  matrix.clearDisplay(0);
  drawReady();
}

void loop() {
  checkButton();

  if (running) {
    unsigned long now = millis();
    if (now - lastFrameTime >= FRAME_INTERVAL_MS) {
      lastFrameTime = now;
      unsigned long elapsed = now - startTime;
      float progress = (float)elapsed / (float)HOURGLASS_DURATION_MS;

      if (progress >= 1.0f) {
        running = false;
        clearMatrix();
        matrix.setRow(0, 4, B00011000);
        matrix.setRow(0, 5, B00111100);
        matrix.setRow(0, 6, B01111110);
        matrix.setRow(0, 7, B11111111);
      } else {
        drawProgress(progress);
      }
    }
  }
}
