
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

Adafruit_SH1106G display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

void setup() {

  Serial.begin(9600);
  Wire.begin();

  Serial.println("SH1106 OLED TEST STARTED");

  if (!display.begin(OLED_ADDRESS, true)) {
    Serial.println("OLED INITIALIZATION FAILED!");
    while (1);
  }

  Serial.println("SH1106 OLED INITIALIZED!");

  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);

  display.setTextSize(2);
  display.setCursor(10, 5);
  display.println("OLED TEST");

  display.setTextSize(1);
  display.setCursor(10, 35);
  display.println("SH1106 DISPLAY");

  display.setCursor(10, 48);
  display.println("Working Properly");

  display.display();

  delay(3000);
}

void loop() {

  for (int i = 20; i >= 0; i--) {

    display.clearDisplay();

    display.setTextSize(1);
    display.setCursor(20, 5);
    display.println("HAND WASH TIMER");

    display.drawLine(0, 18, 127, 18, SH110X_WHITE);

    display.setTextSize(2);
    display.setCursor(25, 25);
    display.println("TIME LEFT");

    display.setTextSize(3);
    display.setCursor(42, 45);

    if (i < 10) {
      display.print("0");
    }

    display.print(i);

    display.display();

    delay(1000);
  }

  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(12, 25);
  display.println("COMPLETED!");
  display.display();

  delay(2000);
}
