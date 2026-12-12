#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED display settings (0.96-inch, 128x64, I2C)
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

// Sound sensor analog output (AO) connected to A0
#define SOUND_PIN A0

// Adjust these thresholds after checking your sensor readings
const int QUIET_LIMIT  = 50;
const int MEDIUM_LIMIT = 250;
const int LOUD_LIMIT   = 500;

int soundValue = 0;
int noisePercent = 0;

// Read several samples and average them to make the display steadier.
// This is a relative sensor reading, not a calibrated dB measurement.
int readSoundLevel() {
  long total = 0;

  for (int i = 0; i < 20; i++) {
    total += analogRead(SOUND_PIN);
    delay(2);
  }

  return total / 20;
}

const char* getNoiseStatus(int value) {
  if (value < QUIET_LIMIT) {
    return "QUIET";
  } else if (value < MEDIUM_LIMIT) {
    return "NORMAL";
  } else if (value < LOUD_LIMIT) {
    return "LOUD";
  } else {
    return "VERY LOUD";
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(SOUND_PIN, INPUT);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println(F("OLED not found. Check wiring and I2C address."));
    while (true) {
      // Stop here if the OLED cannot be initialized.
    }
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(10, 12);
  display.println(F("NOISE"));
  display.setCursor(10, 36);
  display.println(F("METER"));
  display.display();

  delay(1500);
}

void loop() {
  soundValue = readSoundLevel();

  // Map the analog reading to a relative 0-100 scale.
  // This percentage is for demonstration only, not sound pressure level.
  noisePercent = map(soundValue, 0, 1023, 0, 100);
  noisePercent = constrain(noisePercent, 0, 100);

  const char* status = getNoiseStatus(soundValue);

  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(F("NOISE LEVEL METER"));
  display.drawLine(0, 11, 127, 11, SSD1306_WHITE);

  display.setCursor(0, 16);
  display.print(F("Sensor: "));
  display.println(soundValue);

  display.setCursor(0, 28);
  display.print(F("Status: "));
  display.println(status);

  display.setTextSize(2);
  display.setCursor(0, 40);
  display.print(noisePercent);
  display.print(F("%"));

  // Draw a relative level bar.
  display.drawRect(43, 46, 83, 12, SSD1306_WHITE);
  int barWidth = map(noisePercent, 0, 100, 0, 79);
  display.fillRect(45, 48, barWidth, 8, SSD1306_WHITE);

  display.display();

  Serial.print(F("Sound sensor: "));
  Serial.print(soundValue);
  Serial.print(F(" | Relative level: "));
  Serial.print(noisePercent);
  Serial.print(F("% | Status: "));
  Serial.println(status);

  delay(150);
}
