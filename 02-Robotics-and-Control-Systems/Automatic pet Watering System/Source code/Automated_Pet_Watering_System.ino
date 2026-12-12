/*
  Automated Pet Watering System
  Board: Arduino Uno
  RTC: DS3231 (I2C)
  Relay: 5 V relay module (active-LOW assumed)
  Pump: Low-voltage DC water pump with a separate, correctly rated supply

  Wiring:
    DS3231 VCC -> 5V (use module voltage requirements)
    DS3231 GND -> GND
    DS3231 SDA -> A4
    DS3231 SCL -> A5

    Relay VCC -> 5V
    Relay GND -> GND
    Relay IN  -> D7

  Pump power wiring:
    External pump supply (+) -> Relay COM
    Relay NO                 -> Pump (+)
    Pump (-)                 -> External pump supply (-)

  Important:
    - Do NOT power the pump from an Arduino I/O pin or the Uno 5V pin.
    - The pump supply voltage/current must match the pump rating.
    - This sketch assumes an active-LOW relay module. Change RELAY_ON /
      RELAY_OFF below if your relay module is active-HIGH.
    - Set the RTC time once before use. See the README instructions.
*/

#include <Wire.h>
#include <RTClib.h>

RTC_DS3231 rtc;

const byte RELAY_PIN = 7;

// Most common relay modules are active-LOW.
const byte RELAY_ON  = LOW;
const byte RELAY_OFF = HIGH;

// Watering schedule (24-hour format). Edit these values as needed.
const byte WATERING_TIMES[][2] = {
  {8, 0},   // 08:00 AM
  {18, 0}   // 06:00 PM
};
const byte NUMBER_OF_WATERING_TIMES =
  sizeof(WATERING_TIMES) / sizeof(WATERING_TIMES[0]);

// Pump run duration in seconds. Adjust after testing the water flow.
const unsigned long WATERING_DURATION_MS = 10000UL; // 10 seconds

bool pumpRunning = false;
unsigned long pumpStartedAt = 0;
int lastWateringDay = -1;
int lastWateringMinute = -1;

void stopPump() {
  digitalWrite(RELAY_PIN, RELAY_OFF);
  pumpRunning = false;
  Serial.println(F("Pump OFF"));
}

void startPump() {
  digitalWrite(RELAY_PIN, RELAY_ON);
  pumpRunning = true;
  pumpStartedAt = millis();
  Serial.println(F("Scheduled watering started - Pump ON"));
}

bool isScheduledTime(const DateTime &now) {
  for (byte i = 0; i < NUMBER_OF_WATERING_TIMES; i++) {
    if (now.hour() == WATERING_TIMES[i][0] &&
        now.minute() == WATERING_TIMES[i][1]) {
      return true;
    }
  }
  return false;
}

void setup() {
  Serial.begin(9600);

  // Set relay OFF before normal operation.
  digitalWrite(RELAY_PIN, RELAY_OFF);
  pinMode(RELAY_PIN, OUTPUT);
  stopPump();

  Wire.begin();

  if (!rtc.begin()) {
    Serial.println(F("ERROR: DS3231 RTC not found. Check wiring."));
    while (true) {
      digitalWrite(RELAY_PIN, RELAY_OFF);
      delay(1000);
    }
  }

  // If the RTC lost power, set it to the sketch compile date/time.
  // For a precise initial setup, upload once, then comment this line
  // out and upload again so the RTC keeps its running time.
  if (rtc.lostPower()) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    Serial.println(F("RTC lost power; time set to sketch compile time."));
  }

  Serial.println(F("Automated Pet Watering System Ready"));
}

void loop() {
  DateTime now = rtc.now();

  // Stop the pump after the configured run duration.
  if (pumpRunning &&
      (unsigned long)(millis() - pumpStartedAt) >= WATERING_DURATION_MS) {
    stopPump();
  }

  // Trigger once per scheduled minute/day, if pump is not already running.
  int currentMinuteOfDay = now.hour() * 60 + now.minute();

  if (!pumpRunning &&
      isScheduledTime(now) &&
      (lastWateringDay != now.day() ||
       lastWateringMinute != currentMinuteOfDay)) {

    lastWateringDay = now.day();
    lastWateringMinute = currentMinuteOfDay;
    startPump();
  }

  static unsigned long lastStatusPrint = 0;
  if (millis() - lastStatusPrint >= 5000UL) {
    lastStatusPrint = millis();
    Serial.print(F("RTC time: "));
    if (now.hour() < 10) Serial.print('0');
    Serial.print(now.hour());
    Serial.print(':');
    if (now.minute() < 10) Serial.print('0');
    Serial.print(now.minute());
    Serial.print(F(" | Pump: "));
    Serial.println(pumpRunning ? F("ON") : F("OFF"));
  }

  delay(100);
}
