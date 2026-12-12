# Arduino Uno-Based Noise Level Meter

## 1. Project overview
This project measures the relative intensity of surrounding sound using an analog sound sensor module. An Arduino Uno processes the sensor signal and displays an estimated sound level, a normalized intensity percentage, and a noise category on a 0.96-inch I2C OLED display.

**Important measurement note:** A basic sound sensor module is not a calibrated sound-level meter. The dB value produced by the example sketch is an approximate display estimate derived from the sensor's peak-to-peak output. It must not be treated as a certified or accurate dB(A) measurement. For reliable sound-pressure measurements, calibrate against a reference sound-level meter and use a suitable calibrated microphone/front-end.

## 2. Objectives
- Detect changes in ambient sound intensity.
- Display an estimated sound level in decibels (dB).
- Display a normalized noise-intensity percentage.
- Classify the environment as Quiet, Normal, Moderate, High, or Very High.
- Provide a low-cost educational noise-monitoring prototype.

## 3. Components required

| S.No. | Component | Specification | Qty. | Purpose |
|---:|---|---|---:|---|
| 1 | Arduino Uno | ATmega328P, 5 V | 1 | Main controller |
| 2 | Sound sensor module | Analog output (AO), e.g. microphone sound sensor module | 1 | Detects sound intensity |
| 3 | OLED display | 0.96-inch, 128×64, I2C, SSD1306, usually 0x3C | 1 | Displays dB, percentage and status |
| 4 | USB cable | USB A-to-B, compatible with Uno | 1 | Programming and power |
| 5 | Jumper wires | Male-to-female / male-to-male as required | 1 set | Connections |
| 6 | Breadboard | Standard solderless breadboard | 1 | Prototyping |
| 7 | 5 V supply | Regulated USB/5 V supply | 1 | Power (USB can power the prototype) |

## 4. Circuit connections

### Sound sensor to Arduino Uno
| Sound sensor pin | Arduino Uno |
|---|---|
| VCC | 5V (or module-rated supply) |
| GND | GND |
| AO | A0 |
| DO | Not connected (not used in this sketch) |

### OLED to Arduino Uno (I2C)
| OLED pin | Arduino Uno |
|---|---|
| VCC | 5V only if the OLED breakout supports 5 V; otherwise 3.3V |
| GND | GND |
| SDA | A4 |
| SCL | A5 |

**Check the labels and voltage rating on your exact modules before powering them.** Some OLED boards are 3.3 V-only. Keep all grounds common.

## 5. Working principle
1. The microphone on the sound sensor converts sound pressure variations into an electrical signal.
2. The sensor module conditions the signal and provides an analog output.
3. Arduino Uno samples the analog output and calculates a peak-to-peak amplitude over a short window.
4. The example program maps this amplitude to an approximate display range of 30–100 dB.
5. A percentage is calculated from the same display range (30 dB = 0%, 100 dB = 100%).
6. The OLED refreshes with the estimated dB value, percentage, and status.

## 6. Noise status categories

The following are **project display bands**, not a legal or medical noise-exposure standard.

| Estimated display level | Status | Interpretation |
|---|---|---|
| Below 40 dB | QUIET | Low ambient sound |
| 40 to below 55 dB | NORMAL | Typical quiet indoor environment |
| 55 to below 70 dB | MODERATE | Noticeable sound |
| 70 to below 85 dB | HIGH | Loud environment |
| 85 dB and above | VERY HIGH | Very loud; investigate/reduce exposure |

Thresholds can be adjusted in `getStatus()` to suit the demonstration. The words “Normal” and “Moderate” are separate categories.

## 7. Intensity percentage
The percentage is a normalized indicator for this prototype, not a standardized acoustic percentage:

`Intensity (%) = (Estimated dB - 30) / (100 - 30) × 100`

The result is limited to 0–100%. It is not the percentage of a physical maximum sound pressure.

## 8. Arduino program

### Required Arduino libraries
Install these libraries using Arduino IDE Library Manager:
- Adafruit GFX Library
- Adafruit SSD1306

The `Wire` library is included with the Arduino IDE.

### Complete sketch
```cpp
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDR 0x3C

const int SOUND_PIN = A0;
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Tune these after testing/calibrating your particular sound sensor.
// This is a relative display scale, not a certified sound-level measurement.
const float DB_MIN = 30.0;
const float DB_MAX = 100.0;

float smoothDb = DB_MIN;

float estimateDb() {
  // Measure peak-to-peak amplitude over a short sampling window.
  unsigned long start = millis();
  int signalMin = 1023;
  int signalMax = 0;

  while (millis() - start < 50) {
    int sample = analogRead(SOUND_PIN);
    if (sample < signalMin) signalMin = sample;
    if (sample > signalMax) signalMax = sample;
  }

  int peakToPeak = signalMax - signalMin;

  // Map the measured amplitude to an approximate dB display range.
  // Replace this mapping with calibration against a reference sound meter
  // for meaningful dB estimates. Different modules have different gains.
  float db = DB_MIN + (peakToPeak / 500.0) * (DB_MAX - DB_MIN);
  db = constrain(db, DB_MIN, DB_MAX);
  return db;
}

const char* getStatus(float db) {
  if (db < 40.0) return "QUIET";
  if (db < 55.0) return "NORMAL";
  if (db < 70.0) return "MODERATE";
  if (db < 85.0) return "HIGH";
  return "VERY HIGH";
}

void setup() {
  Serial.begin(9600);
  pinMode(SOUND_PIN, INPUT);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println(F("OLED initialization failed. Check wiring/address."));
    while (true) { delay(10); }
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(F("NOISE LEVEL METER"));
  display.println(F("Initializing..."));
  display.display();
  delay(1200);
}

void loop() {
  float measuredDb = estimateDb();

  // Simple smoothing to reduce flickering.
  smoothDb = 0.75 * smoothDb + 0.25 * measuredDb;

  int percentage = (int)round((smoothDb - DB_MIN) * 100.0 / (DB_MAX - DB_MIN));
  percentage = constrain(percentage, 0, 100);
  const char* status = getStatus(smoothDb);

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(F("NOISE LEVEL METER"));

  display.setTextSize(2);
  display.setCursor(0, 15);
  display.print(smoothDb, 1);
  display.println(F(" dB"));

  display.setTextSize(1);
  display.setCursor(0, 39);
  display.print(F("Intensity: "));
  display.print(percentage);
  display.println(F("%"));

  display.setCursor(0, 53);
  display.print(F("Status: "));
  display.print(status);

  display.display();

  Serial.print(F("Estimated level: "));
  Serial.print(smoothDb, 1);
  Serial.print(F(" dB | Intensity: "));
  Serial.print(percentage);
  Serial.print(F("% | Status: "));
  Serial.println(status);

  delay(150);
}

```

## 9. Upload and testing procedure
1. Connect the sound sensor and OLED as shown in the wiring tables.
2. In Arduino IDE, select **Tools → Board → Arduino Uno** and the correct COM/serial port.
3. Install Adafruit GFX and Adafruit SSD1306 libraries.
4. Paste the sketch and upload it.
5. If the display remains blank, verify SDA=A4, SCL=A5, power rating, and the OLED I2C address (commonly 0x3C; some modules use 0x3D).
6. Test with quiet surroundings, normal conversation, and louder sound at a safe distance.
7. Observe changes in dB estimate, percentage, and status.

## 10. Calibration and limitations
- Sensor modules differ in microphone sensitivity, amplifier gain, frequency response, and output bias.
- The example peak-to-peak mapping is only a demonstration scale. It does not convert acoustic pressure to true SPL.
- To calibrate, compare readings with a trusted reference sound-level meter at several steady sound levels, then fit an appropriate mapping for the specific sensor and enclosure.
- A-weighting, microphone calibration, frequency response, averaging time, and measurement geometry matter for formal dB(A) measurements.
- Do not use this prototype for occupational safety, legal compliance, medical decisions, or official noise surveys.

## 11. Applications
- Educational demonstrations of sound sensing and microcontrollers.
- Classroom and laboratory noise-awareness projects.
- Basic comparative monitoring of sound levels in rooms.
- Prototype smart-city or IoT noise-monitoring nodes (with suitable calibrated hardware for real measurements).

## 12. Future enhancements
- Add an SD card module for data logging.
- Add Wi-Fi using ESP8266/ESP32 for remote monitoring.
- Add date/time stamping and a web dashboard.
- Use a calibrated microphone and proper acoustic front-end for more accurate dB(A) readings.
- Add a warning LED or buzzer for configurable high-noise alerts.

## 13. Conclusion
The project demonstrates sound sensing, analog signal acquisition, microcontroller processing, and OLED visualization. It provides a useful educational indication of relative noise intensity. Accurate sound-pressure measurements require calibration and suitable measurement hardware.
