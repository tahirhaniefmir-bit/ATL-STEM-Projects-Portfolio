
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED SETTINGS
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

// ULTRASONIC SENSOR PINS
#define TRIG_PIN 10
#define ECHO_PIN 9

// MAXIMUM SHELF MEASUREMENT RANGE
#define MAX_RANGE 35.0

float distance;
float availableSpace;
int spacePercentage;

void setup() {

  Serial.begin(9600);
  Wire.begin();

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  // INITIALIZE OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED INITIALIZATION FAILED!");
    while (1);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(10, 10);
  display.println("SMART");

  display.setCursor(10, 32);
  display.println("SHELF");

  display.display();

  delay(2000);

  Serial.println("==============================");
  Serial.println(" SMART SHELF SPACE MONITOR");
  Serial.println("==============================");
}

void loop() {

  // SEND ULTRASONIC TRIGGER
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  // READ ECHO
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 25000);

  if (duration == 0) {

    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(10, 15);
    display.println("SMART SHELF");

    display.setCursor(10, 35);
    display.println("NO OBJECT DETECTED");

    display.display();

    Serial.println("No ultrasonic echo detected.");

    delay(500);
    return;
  }

  // CALCULATE DISTANCE IN CM
  distance = duration * 0.0343 / 2.0;

  // LIMIT MEASUREMENT TO 35 CM
  if (distance > MAX_RANGE) {
    distance = MAX_RANGE;
  }

  // AVAILABLE SPACE
  availableSpace = distance;

  // CALCULATE SPACE PERCENTAGE
  spacePercentage = (availableSpace / MAX_RANGE) * 100;

  spacePercentage = constrain(spacePercentage, 0, 100);

  // DETERMINE SHELF STATUS
  String shelfStatus;

  if (spacePercentage >= 70) {
    shelfStatus = "MORE SPACE";
  }
  else if (spacePercentage >= 30) {
    shelfStatus = "PARTLY FULL";
  }
  else {
    shelfStatus = "ALMOST FULL";
  }

  // SERIAL MONITOR
  Serial.println("------------------------------");

  Serial.print("Available Space: ");
  Serial.print(availableSpace, 1);
  Serial.println(" cm");

  Serial.print("Space Percentage: ");
  Serial.print(spacePercentage);
  Serial.println("%");

  Serial.print("Shelf Status: ");
  Serial.println(shelfStatus);

  // OLED DISPLAY
  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(25, 0);
  display.println("SMART SHELF");

  display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

  display.setCursor(0, 17);
  display.print("Free Space:");

  display.setTextSize(2);
  display.setCursor(0, 28);
  display.print(availableSpace, 1);
  display.print(" cm");

  display.setTextSize(1);
  display.setCursor(0, 49);
  display.print("Available: ");
  display.print(spacePercentage);
  display.print("%");

  display.setCursor(0, 58);
  display.print("Status: ");
  display.print(shelfStatus);

  display.display();

  delay(500);
}
