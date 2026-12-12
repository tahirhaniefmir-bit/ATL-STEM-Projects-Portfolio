/*
  Automated Pet Feeder - Arduino UNO + DS3231 + Servo

  Libraries:
    - RTClib by Adafruit
    - Servo (Arduino library)

  Wiring:
    DS3231: VCC -> 5V, GND -> GND, SDA -> A4, SCL -> A5
    Servo:  signal -> D9, servo power -> suitable external regulated supply
    IMPORTANT: Join external servo supply GND to Arduino GND.
    Do not power a loaded servo from the UNO 5V pin.

  Example feeding schedule: 08:00, 14:00, 20:00 (24-hour clock).
  Set a slot's hour to -1 to disable it.

  Set RTC time:
    If the RTC is new or its battery was removed, uncomment the
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__))); line in setup(),
    upload once, then comment it again and upload a second time.
*/

#include <Wire.h>
#include <RTClib.h>
#include <Servo.h>

RTC_DS3231 rtc;
Servo feederServo;

const byte SERVO_PIN = 9;

// Adjust these angles to suit your wheel. Avoid mechanical hard stops.
const int SERVO_HOME_ANGLE = 10;
const int SERVO_DISPENSE_ANGLE = 100;
const unsigned long DISPENSE_HOLD_MS = 900;

// Feeding schedule (24-hour time). Use -1 for an unused slot.
const int FEED_HOUR_1 = 8;
const int FEED_MINUTE_1 = 0;
const int FEED_HOUR_2 = 14;
const int FEED_MINUTE_2 = 0;
const int FEED_HOUR_3 = 20;
const int FEED_MINUTE_3 = 0;

const byte FEED_SLOTS = 3;
int feedHours[FEED_SLOTS] = {
  FEED_HOUR_1, FEED_HOUR_2, FEED_HOUR_3
};
int feedMinutes[FEED_SLOTS] = {
  FEED_MINUTE_1, FEED_MINUTE_2, FEED_MINUTE_3
};

// RAM-only duplicate guard: prevents multiple dispensing during the
// same scheduled minute while the board remains powered.
int lastFedYear = -1;
int lastFedMonth = -1;
int lastFedDay = -1;
int lastFedSlot = -1;

void dispenseFood() {
  Serial.println(F("Dispensing food..."));
  feederServo.write(SERVO_DISPENSE_ANGLE);
  delay(DISPENSE_HOLD_MS);
  feederServo.write(SERVO_HOME_ANGLE);
  delay(500);
  Serial.println(F("Dispense cycle complete."));
}

void checkFeedingSchedule(const DateTime &now) {
  for (byte slot = 0; slot < FEED_SLOTS; slot++) {
    if (feedHours[slot] < 0 || feedHours[slot] > 23 ||
        feedMinutes[slot] < 0 || feedMinutes[slot] > 59) {
      continue;
    }

    bool scheduleMatches =
      (now.hour() == feedHours[slot]) &&
      (now.minute() == feedMinutes[slot]);

    bool alreadyFed =
      (lastFedYear == now.year()) &&
      (lastFedMonth == now.month()) &&
      (lastFedDay == now.day()) &&
      (lastFedSlot == slot);

    if (scheduleMatches && !alreadyFed) {
      // Mark before moving the servo to reduce duplicate triggers.
      lastFedYear = now.year();
      lastFedMonth = now.month();
      lastFedDay = now.day();
      lastFedSlot = slot;

      Serial.print(F("Feed slot "));
      Serial.print(slot + 1);
      Serial.print(F(" at "));
      Serial.print(now.timestamp(DateTime::TIMESTAMP_TIME));
      Serial.println();

      dispenseFood();
    }
  }
}

void setup() {
  Serial.begin(9600);
  Wire.begin();

  feederServo.attach(SERVO_PIN);
  feederServo.write(SERVO_HOME_ANGLE);
  delay(500);

  if (!rtc.begin()) {
    Serial.println(F("ERROR: DS3231 not found. Check wiring."));
    while (true) {
      delay(100);
    }
  }

  if (rtc.lostPower()) {
    Serial.println(F("RTC lost power; setting time to sketch compile time."));
    // Uncomment the next line for ONE upload if the RTC needs setting.
    // rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  Serial.println(F("Automated Pet Feeder ready."));
  Serial.println(F("Schedule: 08:00, 14:00, 20:00 by default."));
}

void loop() {
  DateTime now = rtc.now();

  static int lastPrintedMinute = -1;
  if (now.minute() != lastPrintedMinute) {
    lastPrintedMinute = now.minute();
    Serial.print(F("RTC: "));
    Serial.print(now.timestamp(DateTime::TIMESTAMP_FULL));
    Serial.println();
  }

  checkFeedingSchedule(now);
  delay(500);
}
