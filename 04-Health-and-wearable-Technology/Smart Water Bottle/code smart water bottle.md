
#include <Wire.h>
#include <RTClib.h>

// ========================================
// SMART WATER BOTTLE REMINDER SYSTEM
// Arduino Nano + DS3231 + Buzzer + Button
// ========================================

RTC_DS3231 rtc;

// Pin definitions
const int BUZZER_PIN = 8;
const int BUTTON_PIN = 2;

// Reminder interval in minutes
const unsigned long REMINDER_INTERVAL_MIN = 60;

// Set true ONCE to set RTC to the computer's
// compilation date/time, then change to false.
const bool SET_RTC_TIME = false;

// Reminder state
bool reminderActive = false;
bool lastButtonState = HIGH;

unsigned long lastReminderMillis = 0;
unsigned long lastDebounceMillis = 0;

const unsigned long DEBOUNCE_DELAY = 50;
unsigned long buttonPressStart = 0;

void setup() {
  Serial.begin(9600);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  digitalWrite(BUZZER_PIN, LOW);

  Wire.begin();

  if (!rtc.begin()) {
    Serial.println("ERROR: RTC not detected!");
    while (1) {
      digitalWrite(BUZZER_PIN, LOW);
    }
  }

  if (SET_RTC_TIME) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    Serial.println("RTC time set from compilation time.");
  }

  Serial.println("SMART WATER BOTTLE READY");
  Serial.println("Press button to stop reminder.");

  // Start first reminder interval from startup
  lastReminderMillis = millis();
}

void loop() {
  DateTime now = rtc.now();

  // Display current time periodically
  static unsigned long lastPrint = 0;

  if (millis() - lastPrint >= 5000) {
    lastPrint = millis();

    char timeBuffer[] = "YYYY-MM-DD hh:mm:ss";
    Serial.print("Current time: ");
    Serial.println(now.toString(timeBuffer));
  }

  // Check reminder interval
  if (!reminderActive &&
      millis() - lastReminderMillis >=
      REMINDER_INTERVAL_MIN * 60000UL) {

    reminderActive = true;
    buttonPressStart = millis();

    Serial.println("REMINDER: TIME TO DRINK WATER!");
  }

  // Buzzer stays ON until button is pressed
  digitalWrite(BUZZER_PIN,
               reminderActive ? HIGH : LOW);

  // Button debouncing
  bool reading = digitalRead(BUTTON_PIN);

  if (reading != lastButtonState) {
    lastDebounceMillis = millis();
  }

  if (millis() - lastDebounceMillis > DEBOUNCE_DELAY) {

    // Button pressed: HIGH -> LOW
    if (reading == LOW && !reminderActive) {
      // No action when reminder is inactive
    }

    if (reading == LOW && reminderActive) {
      reminderActive = false;
      lastReminderMillis = millis();

      digitalWrite(BUZZER_PIN, LOW);

      Serial.println("Reminder acknowledged!");
      Serial.println("Next reminder in 60 minutes.");
    }
  }

  lastButtonState = reading;
}
