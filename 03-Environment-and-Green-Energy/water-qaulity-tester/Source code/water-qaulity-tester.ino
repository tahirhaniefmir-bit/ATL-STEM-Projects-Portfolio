
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// OLED SETTINGS - SAME AS VISITOR COUNTER
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// SENSOR PINS
#define TURBIDITY_PIN A0
#define METAL_SENSOR_PIN A1
#define DHT_PIN 3
#define DHT_TYPE DHT11

DHT dht(DHT_PIN, DHT_TYPE);

// SENSOR VARIABLES
int turbidityValue = 0;
int metalValue = 0;

float temperature = 0;
float humidity = 0;

unsigned long previousMillis = 0;
const unsigned long interval = 2000;

void setup() {

  Serial.begin(9600);

  // START I2C
  Wire.begin();

  // START DHT11
  dht.begin();

  // START OLED - SAME INITIALIZATION AS VISITOR COUNTER
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {

    Serial.println("OLED initialization failed!");

    while (true);
  }

  // STARTUP SCREEN
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(15, 15);
  display.println("WATER QUALITY");

  display.setCursor(35, 30);
  display.println("TESTER");

  display.display();

  Serial.println("==============================");
  Serial.println("     WATER QUALITY TESTER");
  Serial.println("==============================");

  delay(2000);
}

void loop() {

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {

    previousMillis = currentMillis;

    // READ TURBIDITY SENSOR
    turbidityValue = analogRead(TURBIDITY_PIN);

    // READ METAL SENSOR ANALOG OUTPUT
    metalValue = analogRead(METAL_SENSOR_PIN);

    // READ DHT11
    float newTemperature = dht.readTemperature();
    float newHumidity = dht.readHumidity();

    if (!isnan(newTemperature)) {
      temperature = newTemperature;
    }

    if (!isnan(newHumidity)) {
      humidity = newHumidity;
    }

    // TURBIDITY ESTIMATE
    // This is an approximate percentage, not a calibrated NTU value.
    int turbidityPercent = map(turbidityValue, 800, 300, 0, 100);
    turbidityPercent = constrain(turbidityPercent, 0, 100);

    // SERIAL MONITOR
    Serial.println();
    Serial.println("------ SENSOR READINGS ------");

    Serial.print("Turbidity Raw: ");
    Serial.println(turbidityValue);

    Serial.print("Turbidity Estimate: ");
    Serial.print(turbidityPercent);
    Serial.println("%");

    Serial.print("Metal Sensor Raw: ");
    Serial.println(metalValue);

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");

    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");

    // OLED DISPLAY
    display.clearDisplay();

    display.setTextColor(SSD1306_WHITE);

    // TITLE
    display.setTextSize(1);
    display.setCursor(15, 0);
    display.println("WATER QUALITY TESTER");

    display.drawLine(0, 11, 127, 11, SSD1306_WHITE);

    // TURBIDITY
    display.setCursor(0, 15);
    display.print("Turbidity: ");
    display.print(turbidityPercent);
    display.println("%");

    // RAW TURBIDITY
    display.setCursor(0, 25);
    display.print("Turbidity Raw: ");
    display.println(turbidityValue);

    // METAL SENSOR
    display.setCursor(0, 35);
    display.print("Metal Sensor: ");
    display.println(metalValue);

    // TEMPERATURE
    display.setCursor(0, 45);
    display.print("Temp: ");
    display.print(temperature, 1);
    display.print(" C");

    // HUMIDITY
    display.setCursor(0, 55);
    display.print("Humidity: ");
    display.print(humidity, 0);
    display.print("%");

    // IMPORTANT: SEND DATA TO OLED
    display.display();
  }
}
