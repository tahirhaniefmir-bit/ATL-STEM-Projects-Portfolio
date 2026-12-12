# Arduino UV Index Monitor

An Arduino Uno-based UV monitoring prototype using an analog GUVA-S12SD UV sensor module and a 0.96-inch I²C OLED (SSD1306). The device samples the sensor, smooths readings, estimates a UV index using configurable calibration coefficients, and displays the UV index, risk category, and recommended protection message.

> **Important calibration note:** GUVA-S12SD breakout boards differ in their analogue output circuitry, and raw ADC values are not a universally valid UV Index. The firmware therefore uses a configurable linear calibration model. Set `CAL_SLOPE` and `CAL_OFFSET` using measurements from a trusted UV Index meter or a calibrated reference source before treating readings as meaningful. The default coefficients are demonstration placeholders, not certified calibration values. This is an educational prototype, not a medical or safety instrument.

## Features

- Arduino Uno with 10-bit ADC sampling.
- Moving-average filter to reduce short-term noise.
- Configurable linear calibration: `UV Index = max(0, slope × sensorVoltage + offset)`.
- UV risk categories and protection guidance.
- SSD1306 OLED status screen with live UV index and sensor voltage.
- Optional buzzer and status LED warning outputs.
- Non-blocking refresh timing using `millis()`.

## Hardware

| Item | Notes |
|---|---|
| Arduino Uno | Main controller |
| GUVA-S12SD analogue UV sensor module | Analogue output to A0; check your module's pin labels and voltage limits |
| 0.96-inch OLED, SSD1306, I²C | Usually 128×64; verify address (commonly 0x3C) |
| Optional active buzzer | Driven from D8; use a transistor driver if required by buzzer current |
| Optional LED + 220 Ω resistor | D9 to resistor, LED, then GND |
| Breadboard and jumper wires | Prototyping |

## Wiring

### UV sensor
- Sensor `VCC` → Arduino `5V` **only if the module is rated for 5 V**; otherwise use its specified supply.
- Sensor `GND` → Arduino `GND`.
- Sensor `OUT` / `AO` → Arduino `A0`.

### OLED (I²C)
- `VCC` → module-rated supply (many breakout boards accept 5 V, some are 3.3 V only).
- `GND` → `GND`.
- `SDA` → Arduino Uno `A4`.
- `SCL` → Arduino Uno `A5`.

### Optional alerts
- LED anode → D9 through 220 Ω resistor; LED cathode → GND.
- Active buzzer signal → D8 and buzzer GND → GND, provided its current is within the pin limit. Otherwise use a transistor driver and suitable base/gate resistor.

All modules must share a common ground. Never connect a sensor output above the Arduino input voltage limit. Check the exact breakout-board datasheets before wiring.

## Software setup

1. Install the Arduino IDE.
2. In Library Manager, install **Adafruit GFX Library** and **Adafruit SSD1306**.
3. Select **Arduino Uno** and the correct serial port.
4. Upload `uv_index_monitor.ino` (the complete sketch is included below).
5. Open Serial Monitor at 9600 baud for diagnostics.
6. If the OLED is blank, verify its I²C address (`0x3C` or `0x3D`) and supply voltage.

## Calibration

1. Place the prototype and a trusted UV Index meter side-by-side under stable UV conditions.
2. Record sensor voltage and reference UV Index at several levels.
3. Fit a linear model `reference_UVI = slope × voltage + offset` (or use a more suitable model if the sensor/module response requires it).
4. Update `CAL_SLOPE` and `CAL_OFFSET`, then validate against additional readings.
5. Recheck calibration after changing the sensor, enclosure, diffuser, or analogue wiring.

The voltage calculation uses the Uno's nominal 5 V ADC reference. If you use a different reference, update `ADC_REFERENCE_V`.

## UV risk bands used

| UV Index | Category | General guidance |
|---:|---|---|
| 0–2 | Low | Minimal protection usually needed |
| 3–5 | Moderate | Seek shade; use protective clothing, hat, and sunscreen |
| 6–7 | High | Protection essential; reduce midday exposure |
| 8–10 | Very High | Extra protection; avoid prolonged midday exposure |
| 11+ | Extreme | Minimize sun exposure; use all available protection |

These are general public-health categories. Follow local health guidance.

## Arduino sketch

```cpp
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define OLED_ADDRESS  0x3C

const uint8_t UV_PIN = A0;
const uint8_t LED_PIN = 9;       // Optional
const uint8_t BUZZER_PIN = 8;    // Optional active buzzer

const float ADC_REFERENCE_V = 5.00; // Measure 5V rail for better accuracy
const float ADC_MAX_COUNT = 1023.0;

// PLACEHOLDERS: replace with coefficients obtained from calibration.
const float CAL_SLOPE = 1.0;
const float CAL_OFFSET = 0.0;

const uint8_t SAMPLE_COUNT = 12;
const unsigned long UPDATE_INTERVAL_MS = 500;
const unsigned long SERIAL_INTERVAL_MS = 2000;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

float samples[SAMPLE_COUNT];
uint8_t sampleIndex = 0;
uint8_t samplesStored = 0;
unsigned long lastUpdate = 0;
unsigned long lastSerial = 0;

struct UVStatus {
  const char* category;
  const char* advice;
};

UVStatus classifyUV(float uvi) {
  if (uvi < 3.0)  return {"LOW", "Minimal protection"};
  if (uvi < 6.0)  return {"MODERATE", "Shade + sunscreen"};
  if (uvi < 8.0)  return {"HIGH", "Protection essential"};
  if (uvi < 11.0) return {"VERY HIGH", "Avoid midday sun"};
  return {"EXTREME", "Limit sun exposure"};
}

float readSensorVoltage() {
  // Average several quick ADC conversions to reduce conversion noise.
  uint32_t total = 0;
  for (uint8_t i = 0; i < 8; i++) {
    total += analogRead(UV_PIN);
    delayMicroseconds(300);
  }
  float adc = total / 8.0;
  return (adc / ADC_MAX_COUNT) * ADC_REFERENCE_V;
}

float addAndAverage(float newValue) {
  samples[sampleIndex] = newValue;
  sampleIndex = (sampleIndex + 1) % SAMPLE_COUNT;
  if (samplesStored < SAMPLE_COUNT) samplesStored++;

  float total = 0.0;
  for (uint8_t i = 0; i < samplesStored; i++) total += samples[i];
  return total / samplesStored;
}

void drawScreen(float uvi, float voltage, const UVStatus& status) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(F("UV INDEX MONITOR"));
  display.drawLine(0, 11, 127, 11, SSD1306_WHITE);

  display.setCursor(0, 16);
  display.print(F("UV Index: "));
  display.setTextSize(2);
  display.setCursor(65, 14);
  display.print(uvi, 1);

  display.setTextSize(1);
  display.setCursor(0, 39);
  display.print(F("Risk: "));
  display.println(status.category);

  display.setCursor(0, 50);
  display.print(F("Sensor: "));
  display.print(voltage, 2);
  display.println(F(" V"));

  display.display();
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.begin(9600);
  analogReference(DEFAULT);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println(F("OLED init failed: check wiring/address."));
    while (true) { delay(100); }
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(F("UV Monitor starting"));
  display.println(F("Calibrate before use"));
  display.display();
  delay(1200);
}

void loop() {
  const unsigned long now = millis();

  if (now - lastUpdate >= UPDATE_INTERVAL_MS) {
    lastUpdate = now;

    float voltage = readSensorVoltage();
    float filteredVoltage = addAndAverage(voltage);

    // Calibration model; coefficients must be measured for your hardware.
    float uvi = CAL_SLOPE * filteredVoltage + CAL_OFFSET;
    if (uvi < 0.0) uvi = 0.0;

    UVStatus status = classifyUV(uvi);
    drawScreen(uvi, filteredVoltage, status);

    // Optional alerts: LED for High or above; buzzer for Very High or Extreme.
    bool highRisk = (uvi >= 6.0);
    bool veryHighRisk = (uvi >= 8.0);
    digitalWrite(LED_PIN, highRisk ? HIGH : LOW);
    digitalWrite(BUZZER_PIN, veryHighRisk ? HIGH : LOW);

    if (now - lastSerial >= SERIAL_INTERVAL_MS) {
      lastSerial = now;
      Serial.print(F("Voltage_V="));
      Serial.print(filteredVoltage, 3);
      Serial.print(F(", UV_Index_estimate="));
      Serial.print(uvi, 2);
      Serial.print(F(", Category="));
      Serial.println(status.category);
    }
  }
}
```

## Troubleshooting

- **OLED not detected:** confirm SDA=A4, SCL=A5, common ground, supply rating, and I²C address.
- **UV reading stuck at zero/full scale:** check sensor power, output pin, ADC wiring, and whether the output voltage is within 0–5 V.
- **Unstable readings:** improve wiring, avoid loose breadboard contacts, shield the sensor from reflections, and adjust `SAMPLE_COUNT`.
- **Incorrect UV Index:** do not adjust the risk thresholds to hide a calibration problem; calibrate the sensor model against a trusted reference.
- **Buzzer/LED not working:** check polarity and wiring; use a transistor driver for loads exceeding safe GPIO current.

## Limitations and future improvements

- Linear calibration may not describe every sensor module over its full range.
- Sensor orientation, spectral response, enclosure materials, temperature, and ageing affect measurements.
- Add a proper UV-transparent optical diffuser/dome only after verifying its transmission characteristics.
- Future versions could add an RTC, SD-card logging, Wi-Fi/Bluetooth telemetry, battery monitoring, data graphs, and multi-point calibration.

## License

Use and modify for educational projects. Verify component ratings and calibration independently before relying on measurements.
