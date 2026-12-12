#include <Wire.h>
#include <RTClib.h>
#include <DHT.h>
#include <LiquidCrystal_I2C.h>

// -------- Pin configuration --------
#define DHT_PIN 2
#define DHT_TYPE DHT11
#define LDR_PIN A0
#define BUZZER_PIN 8

// -------- LCD and RTC configuration --------
#define LCD_ADDRESS 0x27   // Try 0x3F if your LCD uses that address
#define LCD_COLUMNS 16
#define LCD_ROWS 2

// -------- Alarm configuration --------
const byte ALARM_HOUR = 7;       // Change alarm hour (0-23)
const byte ALARM_MINUTE = 0;     // Change alarm minute (0-59)
const unsigned long ALARM_DURATION_MS = 30000UL; // 30 seconds

RTC_DS3231 rtc;
DHT dht(DHT_PIN, DHT_TYPE);
LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLUMNS, LCD_ROWS);

bool alarmHasTriggeredThisMinute = false;
int lastAlarmDay = -1;
unsigned long alarmStartMillis = 0;
bool alarmActive = false;
unsigned long lastDisplayUpdate = 0;
const unsigned long DISPLAY_INTERVAL_MS = 1000UL;

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.begin(9600);
  Wire.begin();

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Smart Alarm");
  lcd.setCursor(0, 1);
  lcd.print("Clock Starting");

  dht.begin();

  if (!rtc.begin()) {
    lcd.clear();
    lcd.print("RTC not found!");
    while (true) {
      digitalWrite(BUZZER_PIN, LOW);
      delay(100);
    }
  }

  // Set the RTC once using the computer's compile time:
  // 1. Uncomment the next line and upload.
  // 2. Comment it again and upload once more.
  // rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));

  if (rtc.lostPower()) {
    // Sets time to the sketch compile time if the RTC battery was removed
    // or the RTC lost power. Verify the time after uploading.
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  delay(1500);
  lcd.clear();
}

void loop() {
  DateTime now = rtc.now();

  // Reset the one-trigger-per-minute guard after the alarm minute changes.
  if (now.minute() != ALARM_MINUTE || now.hour() != ALARM_HOUR ||
      now.day() != lastAlarmDay) {
    if (!(now.hour() == ALARM_HOUR && now.minute() == ALARM_MINUTE &&
          now.day() == lastAlarmDay)) {
      alarmHasTriggeredThisMinute = false;
    }
  }

  // Trigger once per day when the configured alarm time is reached.
  if (now.hour() == ALARM_HOUR &&
      now.minute() == ALARM_MINUTE &&
      !alarmHasTriggeredThisMinute) {
    alarmActive = true;
    alarmHasTriggeredThisMinute = true;
    lastAlarmDay = now.day();
    alarmStartMillis = millis();
  }

  // Stop the alarm after the configured duration.
  if (alarmActive && millis() - alarmStartMillis >= ALARM_DURATION_MS) {
    alarmActive = false;
  }

  digitalWrite(BUZZER_PIN, alarmActive ? HIGH : LOW);

  // Refresh LCD once per second.
  if (millis() - lastDisplayUpdate >= DISPLAY_INTERVAL_MS) {
    lastDisplayUpdate = millis();
    updateDisplay(now);
  }
}

void updateDisplay(const DateTime &now) {
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();
  int lightLevel = analogRead(LDR_PIN);

  // First line: time and alarm indicator
  lcd.setCursor(0, 0);
  printTwoDigits(now.hour());
  lcd.print(':');
  printTwoDigits(now.minute());
  lcd.print(':');
  printTwoDigits(now.second());
  lcd.print(alarmActive ? " AL" : "   ");

  // Second line: temperature and humidity; light is also sent to Serial.
  lcd.setCursor(0, 1);
  if (isnan(temperature) || isnan(humidity)) {
    lcd.print("DHT read error  ");
  } else {
    lcd.print("T:");
    lcd.print((int)temperature);
    lcd.print((char)223);
    lcd.print("C H:");
    lcd.print((int)humidity);
    lcd.print("% ");
  }

  Serial.print("Time: ");
  printSerialTime(now);
  Serial.print(" | Temp: ");
  if (isnan(temperature)) Serial.print("Error");
  else Serial.print(temperature, 1);
  Serial.print(" C | Humidity: ");
  if (isnan(humidity)) Serial.print("Error");
  else Serial.print(humidity, 1);
  Serial.print(" % | LDR: ");
  Serial.println(lightLevel);
}

void printTwoDigits(int value) {
  if (value < 10) lcd.print('0');
  lcd.print(value);
}

void printSerialTime(const DateTime &now) {
  if (now.hour() < 10) Serial.print('0');
  Serial.print(now.hour());
  Serial.print(':');
  if (now.minute() < 10) Serial.print('0');
  Serial.print(now.minute());
  Serial.print(':');
  if (now.second() < 10) Serial.print('0');
  Serial.print(now.second());
}
