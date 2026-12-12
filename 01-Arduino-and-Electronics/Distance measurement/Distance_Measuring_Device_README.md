# Distance Measuring Device Using Arduino Uno, OLED Display and Ultrasonic Sensor

## Overview
This project measures the distance to an object using an HC-SR04 ultrasonic sensor and displays the measured distance on an I2C OLED display. An Arduino Uno reads the sensor's echo time, calculates the distance, and updates the display.

## Components
- Arduino Uno
- HC-SR04 ultrasonic distance sensor
- 0.96-inch I2C OLED display (SSD1306, typically 128 × 64)
- Jumper wires
- Breadboard (optional)
- USB cable or suitable regulated 5 V supply

## Wiring

| Module pin | Arduino Uno |
|---|---|
| HC-SR04 VCC | 5V |
| HC-SR04 GND | GND |
| HC-SR04 TRIG | D9 |
| HC-SR04 ECHO | D10 |
| OLED VCC | 5V only if the particular module supports 5 V; otherwise 3.3V |
| OLED GND | GND |
| OLED SDA | A4 |
| OLED SCL | A5 |

**Important:** Check the voltage requirements printed on your OLED module. Many breakout boards accept 5 V, but some OLED modules are 3.3 V only. Do not connect a 3.3 V-only module to 5 V.

## Required Arduino libraries
Install these libraries from the Arduino IDE Library Manager:
- Adafruit GFX Library
- Adafruit SSD1306

The `Wire` library is included with the Arduino IDE.

## Arduino sketch
```cpp
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define TRIG_PIN 9
#define ECHO_PIN 10

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED not found. Check wiring/address."));
    while (true) {}
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(F("Distance Meter"));
  display.display();
  delay(1000);
}

void loop() {
  // Send a 10 microsecond trigger pulse.
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Timeout prevents the program waiting indefinitely.
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000UL);

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  if (duration == 0) {
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println(F("No echo detected"));
    Serial.println(F("No echo detected"));
  } else {
    float distanceCm = duration * 0.0343f / 2.0f;

    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println(F("Distance:"));

    display.setTextSize(2);
    display.setCursor(0, 20);
    display.print(distanceCm, 1);
    display.println(F(" cm"));

    Serial.print(F("Distance: "));
    Serial.print(distanceCm, 1);
    Serial.println(F(" cm"));
  }

  display.display();
  delay(200);
}
```

## How it works
1. The Arduino sends a short trigger pulse to the HC-SR04.
2. The sensor emits an ultrasonic burst and waits for its reflection.
3. The ECHO pulse duration represents the sound's round-trip travel time.
4. The sketch calculates distance using `distance = duration × 0.0343 / 2` (centimetres).
5. The result is shown on the OLED and printed to the Serial Monitor.

## Setup and testing
1. Wire the modules with power disconnected.
2. Install the required libraries and select **Arduino Uno** and the correct port in Arduino IDE.
3. Upload the sketch.
4. Open the Serial Monitor at **9600 baud** if you want to see readings there too.
5. Place a flat object in front of the sensor and move it closer or farther away.

## Troubleshooting
- **OLED blank:** Check power, GND, SDA/SCL, and the I2C address. `0x3C` is common; some displays use `0x3D`.
- **No echo:** Check TRIG/ECHO wiring, sensor power, and target placement.
- **Unstable readings:** Keep the sensor steady, avoid angled/soft targets, and do not measure too close to the sensor.
- **Compilation error:** Confirm that Adafruit GFX and Adafruit SSD1306 are installed.

## Notes and limitations
- The HC-SR04 is commonly specified for approximately 2–400 cm, but actual usable range and accuracy depend on the target and environment.
- Soft, narrow, or angled surfaces may reflect sound poorly.
- This is an educational prototype, not a precision or safety-critical measuring instrument.
- If your OLED has a different resolution, controller, or I2C address, adjust the sketch accordingly.
