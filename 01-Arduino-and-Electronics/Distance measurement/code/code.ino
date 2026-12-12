#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED display settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

// Ultrasonic sensor pins
const int trigPin = 9;
const int echoPin = 10;

// Variables
long duration;
float distance;

void setup() {

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Initialize OLED (I2C address 0x3C)
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (true);
  }

  // Welcome screen
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(12, 15);
  display.println("DISTANCE");

  display.setCursor(25, 38);
  display.println("METER");

  display.display();

  delay(2000);
}

void loop() {

  // Send ultrasonic pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  // Measure echo duration
  duration = pulseIn(echoPin, HIGH, 30000);

  // Clear OLED
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // Display heading
  display.setTextSize(1);
  display.setCursor(20, 0);
  display.println("DISTANCE MEASURER");

  display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

  if (duration == 0) {

    display.setTextSize(2);
    display.setCursor(12, 28);
    display.println("OUT OF");

    display.setCursor(12, 48);
    display.println("RANGE");

  } 
  else {

    // Calculate distance in centimetres
    distance = duration * 0.0343 / 2.0;

    display.setTextSize(1);
    display.setCursor(35, 20);
    display.println("DISTANCE");

    // Display measured distance
    display.setTextSize(3);
    display.setCursor(12, 35);
    display.print(distance, 1);

    display.setTextSize(2);
    display.print("cm");
  }

  display.display();

  delay(300);
}