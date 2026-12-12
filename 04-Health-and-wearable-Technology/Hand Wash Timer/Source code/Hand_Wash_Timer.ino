/*
  Hand Wash Timer
  Board: Arduino UNO
  Inputs: IR sensor digital output on D2
  Outputs: buzzer on D8, 16x2 I2C LCD (SDA=A4, SCL=A5)

  Library required: LiquidCrystal_I2C
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---- User configuration ----
const byte IR_PIN = 2;
const byte BUZZER_PIN = 8;
const byte IR_ACTIVE_STATE = LOW;       // Change to HIGH if your sensor is active HIGH.
const byte LCD_ADDRESS = 0x27;          // Common alternatives: 0x3F
const unsigned int WASH_TIME_SECONDS = 20;
// ----------------------------

LiquidCrystal_I2C lcd(LCD_ADDRESS, 16, 2);

enum TimerState {
  READY,
  COUNTING,
  COMPLETE,
  WAIT_FOR_HANDS_REMOVED
};

TimerState state = READY;
unsigned long startTime = 0;
unsigned long lastDisplayedSecond = 999;

bool handsDetected() {
  return digitalRead(IR_PIN) == IR_ACTIVE_STATE;
}

void showReady() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("HAND WASH TIMER");
  lcd.setCursor(0, 1);
  lcd.print("Place hands near");
}

void startWashTimer() {
  startTime = millis();
  lastDisplayedSecond = 999;
  state = COUNTING;
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("WASH YOUR HANDS");
}

void showCountdown(unsigned long remaining) {
  lcd.setCursor(0, 1);
  lcd.print("Time left: ");
  if (remaining < 10) lcd.print(' ');
  lcd.print(remaining);
  lcd.print("s   ");
}

void signalComplete() {
  // Three short audible beeps.
  for (byte i = 0; i < 3; i++) {
    tone(BUZZER_PIN, 2000, 180);
    delay(260);
  }
  noTone(BUZZER_PIN);
}

void showComplete() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("WASH COMPLETE");
  lcd.setCursor(0, 1);
  lcd.print("Thank you!");
}

void setup() {
  pinMode(IR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  noTone(BUZZER_PIN);

  lcd.init();
  lcd.backlight();
  showReady();
}

void loop() {
  const bool detected = handsDetected();

  switch (state) {
    case READY:
      if (detected) {
        startWashTimer();
      }
      break;

    case COUNTING: {
      const unsigned long elapsed = millis() - startTime;
      const unsigned long totalMs = (unsigned long)WASH_TIME_SECONDS * 1000UL;

      if (elapsed >= totalMs) {
        showCountdown(0);
        signalComplete();
        showComplete();
        state = WAIT_FOR_HANDS_REMOVED;
      } else {
        const unsigned long remaining =
          (totalMs - elapsed + 999UL) / 1000UL;
        if (remaining != lastDisplayedSecond) {
          showCountdown(remaining);
          lastDisplayedSecond = remaining;
        }
      }
      break;
    }

    case WAIT_FOR_HANDS_REMOVED:
      if (!detected) {
        showReady();
        state = READY;
      }
      break;

    case COMPLETE:
      // Reserved for future extensions.
      state = WAIT_FOR_HANDS_REMOVED;
      break;
  }
}
