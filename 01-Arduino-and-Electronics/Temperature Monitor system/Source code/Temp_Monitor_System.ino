/*
  Temperature Monitor System
  Arduino Nano + DHT11 + I2C OLED (SSD1306 128x64)

  DHT11:
    VCC  -> 5V
    GND  -> GND
    DATA -> D2

  I2C OLED:
    VCC -> module-rated supply (3.3V or 5V; check the board)
    GND -> GND
    SDA -> A4
    SCL -> A5

  Libraries required:
    - DHT sensor library by Adafruit
    - Adafruit Unified Sensor
    - Adafruit GFX Library
    - Adafruit SSD1306

  Common OLED I2C address: 0x3C. Change OLED_ADDRESS to 0x3D
  if that is the address of your module.
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

#define DHT_PIN       2
#define DHT_TYPE      DHT11
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define OLED_ADDRESS  0x3C

DHT dht(DHT_PIN, DHT_TYPE);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void showStartupMessage() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 8);
  display.println(F("Temperature Monitor"));
  display.println();
  display.println(F("Starting sensor..."));
  display.display();
}

void showSensorError() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 8);
  display.println(F("Temperature Monitor"));
  display.println();
  display.println(F("DHT11 read failed!"));
  display.println(F("Check sensor wiring."));
  display.display();
}

void showReadings(float temperature, float humidity) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(F("TEMPERATURE MONITOR"));
  display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 20);
  display.print(F("Temperature"));

  display.setTextSize(2);
  display.setCursor(0, 31);
  display.print(temperature, 1);
  display.print(F(" C"));

  display.setTextSize(1);
  display.setCursor(0, 52);
  display.print(F("Humidity: "));
  display.print(humidity, 1);
  display.print(F(" %"));

  display.display();
}

void setup() {
  Serial.begin(9600);
  dht.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println(F("OLED initialization failed. Check wiring/address."));
    while (true) {
      delay(100);
    }
  }

  showStartupMessage();
  delay(1500);
}

void loop() {
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature(); // Celsius

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println(F("DHT11 read failed."));
    showSensorError();
  } else {
    Serial.print(F("Temperature: "));
    Serial.print(temperature, 1);
    Serial.print(F(" C  Humidity: "));
    Serial.print(humidity, 1);
    Serial.println(F(" %"));

    showReadings(temperature, humidity);
  }

  delay(2000); // DHT11 should not be read too frequently.
}
