/*
  INTERACTIVE LED GAME - DOT COLLECTOR
  Board: Arduino UNO
  Display: 8x8 MAX7219 LED Matrix module
  Controls: 4 push buttons (UP, DOWN, LEFT, RIGHT)

  Wiring:
    MAX7219 DIN -> D11
    MAX7219 CLK -> D13
    MAX7219 CS  -> D10
    MAX7219 VCC -> 5V
    MAX7219 GND -> GND

    UP button    -> D2 and GND
    DOWN button  -> D3 and GND
    LEFT button  -> D4 and GND
    RIGHT button -> D5 and GND

  Install the "LedControl" library from the Arduino Library Manager.
  Buttons use INPUT_PULLUP, so each button is active LOW.

  How to play:
    Move the blinking player dot with the four direction buttons.
    Collect the target dot to increase your score.
    The player and target are displayed on the 8x8 matrix.
    The target relocates after collection. The player wraps around
    the edges. Score and best score are shown in Serial Monitor.
*/

#include <LedControl.h>

// LedControl(dataPin, clockPin, csPin, numberOfDevices)
const byte DIN_PIN = 11;
const byte CLK_PIN = 13;
const byte CS_PIN  = 10;

const byte UP_PIN    = 2;
const byte DOWN_PIN  = 3;
const byte LEFT_PIN  = 4;
const byte RIGHT_PIN = 5;

LedControl matrix(DIN_PIN, CLK_PIN, CS_PIN, 1);

byte playerX = 3;
byte playerY = 3;
byte targetX = 6;
byte targetY = 6;

unsigned int score = 0;
unsigned int bestScore = 0;

unsigned long lastMoveTime = 0;
const unsigned long MOVE_INTERVAL = 180;
unsigned long lastButtonTime = 0;
const unsigned long DEBOUNCE_MS = 90;

void drawGame() {
  matrix.clearDisplay(0);

  // Target is shown as a single LED.
  matrix.setLed(0, targetY, targetX, true);

  // Player is shown as a brighter-looking 2-LED marker when possible.
  matrix.setLed(0, playerY, playerX, true);
}

void placeTarget() {
  // Avoid placing the target on the player.
  do {
    targetX = random(0, 8);
    targetY = random(0, 8);
  } while (targetX == playerX && targetY == playerY);
}

void showScore() {
  Serial.print(F("Score: "));
  Serial.print(score);
  Serial.print(F(" | Best: "));
  Serial.println(bestScore);
}

void checkCollection() {
  if (playerX == targetX && playerY == targetY) {
    score++;
    if (score > bestScore) bestScore = score;
    tone(6, 1200, 70);  // Optional small buzzer on D6; omit if unused.
    placeTarget();
    showScore();
  }
}

void movePlayer() {
  // One movement is accepted per debounce interval.
  if (millis() - lastButtonTime < DEBOUNCE_MS) return;

  bool moved = false;

  if (digitalRead(UP_PIN) == LOW) {
    playerY = (playerY + 7) % 8;
    moved = true;
  } else if (digitalRead(DOWN_PIN) == LOW) {
    playerY = (playerY + 1) % 8;
    moved = true;
  } else if (digitalRead(LEFT_PIN) == LOW) {
    playerX = (playerX + 7) % 8;
    moved = true;
  } else if (digitalRead(RIGHT_PIN) == LOW) {
    playerX = (playerX + 1) % 8;
    moved = true;
  }

  if (moved) {
    lastButtonTime = millis();
    checkCollection();
    drawGame();
  }
}

void setup() {
  Serial.begin(9600);

  pinMode(UP_PIN, INPUT_PULLUP);
  pinMode(DOWN_PIN, INPUT_PULLUP);
  pinMode(LEFT_PIN, INPUT_PULLUP);
  pinMode(RIGHT_PIN, INPUT_PULLUP);

  matrix.shutdown(0, false);
  matrix.setIntensity(0, 5);  // Brightness range: 0 to 15
  matrix.clearDisplay(0);

  randomSeed(analogRead(A0));
  placeTarget();
  drawGame();

  Serial.println(F("INTERACTIVE LED GAME - DOT COLLECTOR"));
  Serial.println(F("Use UP, DOWN, LEFT and RIGHT buttons to collect the target."));
  showScore();
}

void loop() {
  if (millis() - lastMoveTime >= MOVE_INTERVAL) {
    movePlayer();
    lastMoveTime = millis();
  }
}
