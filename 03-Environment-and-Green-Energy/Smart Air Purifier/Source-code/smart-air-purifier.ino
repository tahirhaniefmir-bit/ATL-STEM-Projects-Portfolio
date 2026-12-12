#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int MQ135_PIN = A0;
const int DUST_PIN = A1;
const int LED_PIN = 2;

const int AIR_LIMIT = 700;
const int DUST_LIMIT = 700;

void setup() {
  Serial.begin(9600);

  pinMode(LED_PIN, OUTPUT);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("POLLUTION SYSTEM");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
  delay(2000);
  lcd.clear();

  Serial.println("POLLUTION MONITORING SYSTEM");
  Serial.println("Serial Baud Rate: 9600");
}

void loop() {
  int airRaw = analogRead(MQ135_PIN);
  int dustRaw = analogRead(DUST_PIN);

  // Convert raw readings into signal percentages
  float airPercent = airRaw * 100.0 / 1023.0;
  float dustPercent = dustRaw * 100.0 / 1023.0;

  // Average signal percentage: demonstration index
  int aqiIndex = (int)round((airPercent + dustPercent) / 2.0);

  // Determine air sensor status
  String airStatus;
  if (airRaw < 300) {
    airStatus = "EXCELLENT";
  } else if (airRaw < 500) {
    airStatus = "GOOD";
  } else if (airRaw < AIR_LIMIT) {
    airStatus = "MODERATE";
  } else {
    airStatus = "BAD";
  }

  // Determine dust sensor status
  String dustStatus;
  if (dustRaw < 300) {
    dustStatus = "EXCELLENT";
  } else if (dustRaw < 500) {
    dustStatus = "GOOD";
  } else if (dustRaw < DUST_LIMIT) {
    dustStatus = "MODERATE";
  } else {
    dustStatus = "BAD";
  }

  // LED ON if either sensor exceeds its threshold
  bool warning = (airRaw >= AIR_LIMIT ||
                  dustRaw >= DUST_LIMIT);

  digitalWrite(LED_PIN, warning ? HIGH : LOW);

  // SCREEN 1: Air percentage and status
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Air Signal:");
  lcd.print((int)round(airPercent));
  lcd.print("%");

  lcd.setCursor(0, 1);
  lcd.print("Status:");
  lcd.print(airStatus);

  delay(2000);

  // SCREEN 2: Dust percentage and status
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Dust Signal:");
  lcd.print((int)round(dustPercent));
  lcd.print("%");

  lcd.setCursor(0, 1);
  lcd.print("Status:");
  lcd.print(dustStatus);

  delay(2000);

  // SCREEN 3: Average sensor index
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Avg Index:");
  lcd.print(aqiIndex);

  lcd.setCursor(0, 1);

  if (aqiIndex < 20) {
    lcd.print("EXCELLENT");
  } else if (aqiIndex < 40) {
    lcd.print("GOOD");
  } else if (aqiIndex < 70) {
    lcd.print("MODERATE");
  } else {
    lcd.print("BAD");
  }

  delay(2000);

  // Serial Monitor report
  Serial.println("------------------------");

  Serial.print("MQ135 Reading: ");
  Serial.print(airRaw);
  Serial.print(" | Signal: ");
  Serial.print(airPercent, 1);
  Serial.print("% | Status: ");
  Serial.println(airStatus);

  Serial.print("Dust Reading: ");
  Serial.print(dustRaw);
  Serial.print(" | Signal: ");
  Serial.print(dustPercent, 1);
  Serial.print("% | Status: ");
  Serial.println(dustStatus);

  Serial.print("Average Sensor Index: ");
  Serial.println(aqiIndex);

  Serial.print("Overall Status: ");
  Serial.println(aqiIndex < 20 ? "EXCELLENT" :
                 aqiIndex < 40 ? "GOOD" :
                 aqiIndex < 70 ? "MODERATE" : "BAD");

  Serial.print("LED: ");
  Serial.println(warning ? "ON" : "OFF");

  Serial.println("Index is an educational estimate, not official AQI.");

  delay(1000);
}