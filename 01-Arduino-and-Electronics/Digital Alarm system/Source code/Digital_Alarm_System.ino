/*
  Digital Alarm System
  Board: Arduino UNO
  RTC: DS3231 (I2C)
  Buzzer: Passive piezo buzzer

  Wiring:
    DS3231 VCC -> UNO 5V
    DS3231 GND -> UNO GND
    DS3231 SDA -> UNO A4
    DS3231 SCL -> UNO A5
    Buzzer +  -> UNO D8
    Buzzer -  -> UNO GND

  Library required: RTClib by Adafruit
  Install using Arduino IDE: Library Manager -> search "RTClib" -> Install.

  Set ALARM_HOUR and ALARM_MINUTE below (24-hour format).
  The RTC is set to the computer's compile time once, only if it has lost power
  or is not running. After uploading, open Serial Monitor at 9600 baud.
*/

#include <Wire.h>
#include "RTClib.h"

RTC_DS3231 rtc;

const byte BUZZER_PIN = 8;

// Change these values to set the daily alarm (24-hour format).
const byte ALARM_HOUR = 7;    // 7 = 7:00 AM
const byte ALARM_MINUTE = 0;  // 0 = on the hour

// Prevent the alarm from triggering repeatedly during the same minute/day.
int lastAlarmYear = -1;
int lastAlarmMonth = -1;
int lastAlarmDay = -1;

void soundAlarm() {
  Serial.println(F("ALARM! Press the Arduino RESET button to stop it."));
  // Repeating audible pattern. Reset the board to stop the alarm.
  while (true) {
    tone(BUZZER_PIN, 2000);
    delay(350);
    noTone(BUZZER_PIN);
    delay(250);
    tone(BUZZER_PIN, 1500);
    delay(350);
    noTone(BUZZER_PIN);
    delay(1050);
  }
}

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
  noTone(BUZZER_PIN);
  Serial.begin(9600);
  Wire.begin();

  if (!rtc.begin()) {
    Serial.println(F("ERROR: DS3231 not detected. Check wiring."));
    while (true) {
      tone(BUZZER_PIN, 1000, 150);
      delay(1000);
    }
  }

  // Set RTC only when it has stopped (for example, a missing/flat backup cell).
  if (rtc.lostPower()) {
    Serial.println(F("RTC lost power; setting time to sketch compile time."));
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  Serial.println(F("Digital Alarm System ready."));
  Serial.print(F("Daily alarm: "));
  if (ALARM_HOUR < 10) Serial.print('0');
  Serial.print(ALARM_HOUR);
  Serial.print(':');
  if (ALARM_MINUTE < 10) Serial.print('0');
  Serial.println(ALARM_MINUTE);
}

void loop() {
  DateTime now = rtc.now();

  Serial.print(now.timestamp(DateTime::TIMESTAMP_TIME));
  Serial.print(F("  Alarm at "));
  if (ALARM_HOUR < 10) Serial.print('0');
  Serial.print(ALARM_HOUR);
  Serial.print(':');
  if (ALARM_MINUTE < 10) Serial.print('0');
  Serial.println(ALARM_MINUTE);

  bool alarmTimeReached = (now.hour() == ALARM_HOUR &&
                           now.minute() == ALARM_MINUTE);

  bool alreadyTriggeredToday = (lastAlarmYear == now.year() &&
                                lastAlarmMonth == now.month() &&
                                lastAlarmDay == now.day());

  if (alarmTimeReached && !alreadyTriggeredToday) {
    lastAlarmYear = now.year();
    lastAlarmMonth = now.month();
    lastAlarmDay = now.day();
    soundAlarm();
  }

  delay(1000);
}
