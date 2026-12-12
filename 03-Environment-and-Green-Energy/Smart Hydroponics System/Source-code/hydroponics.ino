#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---------------- OLED SETTINGS ----------------
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

byte oledAddress = 0;
bool oledAvailable = false;

// ---------------- PIN SETTINGS ----------------
const int PH_PIN = A1;
const int RELAY_PIN = 2;

// Change these if your relay module is active HIGH.
const int RELAY_ON  = LOW;
const int RELAY_OFF = HIGH;

// ---------------- PH SETTINGS ----------------
const float PH_MIN = 5.5;
const float PH_MAX = 6.5;

// EXAMPLE calibration voltages only.
// Calibrate your sensor using pH 7.00 and pH 4.00 buffer solutions.
const float PH7_VOLTAGE = 2.50;
const float PH4_VOLTAGE = 3.00;

// ---------------- VARIABLES ----------------
float phValue = 7.0;
float sensorVoltage = 0.0;

bool pumpStatus = false;
bool phValid = false;
bool phSuitable = false;

unsigned long lastSensorRead = 0;
unsigned long lastScreenChange = 0;
unsigned long lastSerialPrint = 0;

const unsigned long SENSOR_INTERVAL = 2000;
const unsigned long SCREEN_INTERVAL = 4000;
const unsigned long SERIAL_INTERVAL = 2000;

int screenNumber = 0;

// ---------------- I2C ADDRESS DETECTION ----------------
bool devicePresent(byte address) {
  Wire.beginTransmission(address);
  return (Wire.endTransmission() == 0);
}

void initializeOLED() {
  Serial.println();
  Serial.println("Checking OLED I2C connection...");

  if (devicePresent(0x3C)) {
    oledAddress = 0x3C;
  }
  else if (devicePresent(0x3D)) {
    oledAddress = 0x3D;
  }
  else {
    oledAvailable = false;
    Serial.println("OLED not detected at 0x3C or 0x3D.");
    Serial.println("Check VCC, GND, SDA and SCL wiring.");
    return;
  }

  Serial.print("OLED detected at address: 0x");
  Serial.println(oledAddress, HEX);

  oledAvailable = display.begin(
    SSD1306_SWITCHCAPVCC,
    oledAddress
  );

  if (oledAvailable) {
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(15, 20);
    display.println("HYDROPONICS");
    display.setCursor(25, 35);
    display.println("SYSTEM READY");
    display.display();

    Serial.println("OLED initialized successfully!");
  }
  else {
    Serial.println("OLED communication detected, but SSD1306 initialization failed.");
    Serial.println("Check whether your display uses an SSD1306 controller.");
  }
}

// ---------------- READ PH SENSOR ----------------
void readPHSensor() {
  long total = 0;

  for (int i = 0; i < 20; i++) {
    total += analogRead(PH_PIN);
    delay(5);
  }

  float averageADC = total / 20.0;

  sensorVoltage = averageADC * (5.0 / 1023.0);

  // Two-point linear calibration
  phValue = 7.0 +
    ((sensorVoltage - PH7_VOLTAGE) * 3.0 /
    (PH4_VOLTAGE - PH7_VOLTAGE));

  // Basic validity check
  phValid = (
    averageADC > 2 &&
    averageADC < 1021 &&
    phValue >= 0.0 &&
    phValue <= 14.0
  );

  phSuitable = (
    phValid &&
    phValue >= PH_MIN &&
    phValue <= PH_MAX
  );

  // Pump control according to the requested pH logic
  if (phSuitable) {
    digitalWrite(RELAY_PIN, RELAY_ON);
    pumpStatus = true;
  }
  else {
    digitalWrite(RELAY_PIN, RELAY_OFF);
    pumpStatus = false;
  }
}

// ---------------- OLED SCREEN 1 ----------------
void screenDashboard() {
  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("HYDROPONICS SYSTEM");
  display.drawLine(0, 11, 127, 11, SSD1306_WHITE);

  display.setCursor(0, 17);
  display.print("pH VALUE: ");
  if (phValid) {
    display.println(phValue, 2);
  } else {
    display.println("INVALID");
  }

  display.setCursor(0, 30);
  display.print("PH RANGE: ");
  display.print(PH_MIN, 1);
  display.print("-");
  display.println(PH_MAX, 1);

  display.setCursor(0, 43);
  display.print("PUMP: ");
  display.println(pumpStatus ? "ON" : "OFF");

  display.setCursor(0, 55);
  display.println("SCREEN 1/4");

  display.display();
}

// ---------------- OLED SCREEN 2 ----------------
void screenPlantStatus() {
  display.clearDisplay();

  display.setCursor(0, 0);
  display.println("PLANT & WATER STATUS");
  display.drawLine(0, 11, 127, 11, SSD1306_WHITE);

  display.setCursor(0, 17);
  display.print("Water pH: ");
  if (phValid) {
    display.println(phValue, 2);
  } else {
    display.println("INVALID");
  }

  display.setCursor(0, 30);
  display.print("Water: ");
  display.println(phSuitable ? "pH SUITABLE" : "CHECK pH");

  display.setCursor(0, 43);
  display.print("Plant growth: ");
  display.println("N/A");

  display.setCursor(0, 55);
  display.println("SCREEN 2/4");

  display.display();
}

// ---------------- OLED SCREEN 3 ----------------
void screenSystemStatus() {
  display.clearDisplay();

  display.setCursor(0, 0);
  display.println("SYSTEM STATUS");
  display.drawLine(0, 11, 127, 11, SSD1306_WHITE);

  display.setCursor(0, 17);
  display.print("pH sensor: ");
  display.println(phValid ? "WORKING" : "CHECK");

  display.setCursor(0, 30);
  display.print("pH condition: ");
  display.println(phSuitable ? "NORMAL" : "OUT OF RANGE");

  display.setCursor(0, 43);
  display.print("Pump status: ");
  display.println(pumpStatus ? "RUNNING" : "STOPPED");

  display.setCursor(0, 55);
  display.println("SCREEN 3/4");

  display.display();
}

// ---------------- OLED SCREEN 4 ----------------
void screenSensorInfo() {
  display.clearDisplay();

  display.setCursor(0, 0);
  display.println("SENSOR INFORMATION");
  display.drawLine(0, 11, 127, 11, SSD1306_WHITE);

  display.setCursor(0, 17);
  display.print("Voltage: ");
  display.print(sensorVoltage, 2);
  display.println(" V");

  display.setCursor(0, 30);
  display.print("pH value: ");
  if (phValid) {
    display.println(phValue, 2);
  } else {
    display.println("INVALID");
  }

  display.setCursor(0, 43);
  display.println("Growth: NOT MEASURED");

  display.setCursor(0, 55);
  display.println("SCREEN 4/4");

  display.display();
}

// ---------------- CHANGE OLED SCREENS ----------------
void updateOLED() {
  if (!oledAvailable) return;

  switch (screenNumber) {
    case 0:
      screenDashboard();
      break;

    case 1:
      screenPlantStatus();
      break;

    case 2:
      screenSystemStatus();
      break;

    case 3:
      screenSensorInfo();
      break;
  }
}

// ---------------- SERIAL MONITOR ----------------
void updateSerialMonitor() {
  Serial.println();
  Serial.println("====== HYDROPONICS SYSTEM ======");

  if (phValid) {
    Serial.print("pH Value: ");
    Serial.println(phValue, 2);
  } else {
    Serial.println("pH Value: INVALID SENSOR READING");
  }

  Serial.print("Sensor Voltage: ");
  Serial.print(sensorVoltage, 3);
  Serial.println(" V");

  Serial.print("pH Condition: ");
  Serial.println(phSuitable ? "SUITABLE" : "UNSUITABLE");

  Serial.print("Pump Status: ");
  Serial.println(pumpStatus ? "ON" : "OFF");

  Serial.print("Plant Status: ");
  Serial.println(phSuitable ? "WATER pH SUITABLE" : "CHECK WATER pH");

  Serial.println("Plant Growth: NOT MEASURED");
  Serial.print("OLED Status: ");
  Serial.println(oledAvailable ? "CONNECTED" : "NOT DETECTED");

  Serial.print("OLED Screen: ");
  Serial.println(screenNumber + 1);

  Serial.println("===============================");
}

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(9600);

  pinMode(RELAY_PIN, OUTPUT);

  // Pump OFF at startup
  digitalWrite(RELAY_PIN, RELAY_OFF);

  Wire.begin();
  Wire.setClock(100000);

  delay(300);

  initializeOLED();

  readPHSensor();

  if (oledAvailable) {
    updateOLED();
  }

  updateSerialMonitor();
}

// ---------------- MAIN LOOP ----------------
void loop() {
  unsigned long currentMillis = millis();

  // Read pH and control pump every 2 seconds
  if (currentMillis - lastSensorRead >= SENSOR_INTERVAL) {
    lastSensorRead = currentMillis;

    readPHSensor();
  }

  // Change OLED screen every 4 seconds
  if (currentMillis - lastScreenChange >= SCREEN_INTERVAL) {
    lastScreenChange = currentMillis;

    screenNumber++;
    if (screenNumber > 3) {
      screenNumber = 0;
    }

    updateOLED();
  }

  // Print information every 2 seconds
  if (currentMillis - lastSerialPrint >= SERIAL_INTERVAL) {
    lastSerialPrint = currentMillis;

    updateSerialMonitor();
  }
}