# Bidirectional Visitor Counter using Arduino Uno, Dual IR Sensors & OLED

A real-time bidirectional people/visitor counter built with an **Arduino Uno**, two **IR Infrared Obstacle Avoidance Sensors**, and a **0.96" I2C OLED Display (SSD1306)**. The system detects the direction of movement (Entry vs. Exit) and displays total entries, total exits, and current room occupancy.

---

## Features
* **Bidirectional Detection:** Distinguishes between people entering and leaving using two sequential IR sensor triggers.
* **Live Occupancy Tracking:** Calculates and displays `IN`, `OUT`, and current `INSIDE` count in real time.
* **Crisp OLED Readout:** Uses a 128x64 I2C OLED display for clear visibility with minimal wiring (only 2 data pins).
* **Underflow Protection:** Prevents current occupancy count from dropping below zero.

---

## Hardware Components
| Component | Quantity | Specification / Notes |
| :--- | :---: | :--- |
| **Arduino Uno R3** | 1 | ATmega328P microcontroller board |
| **IR Obstacle Sensor Module** | 2 | Active-LOW digital output, 3.3V–5V compatible |
| **0.96" OLED Display** | 1 | 128x64 resolution, SSD1306 driver, I2C interface (`0x3C`) |
| **Breadboard** | 1 | Standard 400-point or 830-point solderless breadboard |
| **Jumper Wires** | 10 | Male-to-Female & Male-to-Male Dupont wires |
| **USB Type-B Cable / 9V Adapter** | 1 | For programming and powering the Arduino Uno |

---

## Circuit Wiring & Pinout

### 1. IR Sensor 1 (Entry Sensor — Placed at Outer Doorway)
* **VCC** → Arduino `5V`
* **GND** → Arduino `GND`
* **OUT** → Arduino Digital Pin `D2`

### 2. IR Sensor 2 (Exit Sensor — Placed at Inner Doorway)
* **VCC** → Arduino `5V`
* **GND** → Arduino `GND`
* **OUT** → Arduino Digital Pin `D3`

### 3. 0.96" I2C OLED Display (SSD1306)
* **VCC** → Arduino `5V` (or `3.3V`)
* **GND** → Arduino `GND`
* **SDA** → Arduino Analog Pin `A4`
* **SCL** → Arduino Analog Pin `A5`

---

## Working Principle
1. **Entry Sequence (`IR1` → `IR2`):** When a person walks in, **IR Sensor 1 (D2)** triggers first, followed by **IR Sensor 2 (D3)** within the timeout window. The `IN` counter increments by 1 and `INSIDE` count increases by 1.
2. **Exit Sequence (`IR2` → `IR1`):** When a person walks out, **IR Sensor 2 (D3)** triggers first, followed by **IR Sensor 1 (D2)**. The `OUT` counter increments by 1 and `INSIDE` count decreases by 1 (minimum 0).

---

## Arduino Source Code (`visitor_counter.ino`)

### Required Libraries
Install via **Arduino IDE → Sketch → Include Library → Manage Libraries**:
1. `Adafruit SSD1306`
2. `Adafruit GFX Library`

```cpp
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const int irEntryPin = 2; // Outer IR sensor (Entry)
const int irExitPin  = 3; // Inner IR sensor (Exit)

int inCount = 0;
int outCount = 0;
int currentCount = 0;

int state = 0; // 0 = Idle, 1 = Entry triggered first, 2 = Exit triggered first
unsigned long triggerTime = 0;
const unsigned long timeout = 2000; // 2-second window to complete pass

void setup() {
  pinMode(irEntryPin, INPUT);
  pinMode(irExitPin, INPUT);
  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }
  updateDisplay();
}

void loop() {
  // Most IR obstacle modules output LOW when an object is detected
  bool entryDetected = (digitalRead(irEntryPin) == LOW);
  bool exitDetected  = (digitalRead(irExitPin) == LOW);

  if (state == 0) {
    if (entryDetected && !exitDetected) {
      state = 1;
      triggerTime = millis();
    } else if (exitDetected && !entryDetected) {
      state = 2;
      triggerTime = millis();
    }
  } 
  else if (state == 1) {
    if (exitDetected) {
      inCount++;
      currentCount++;
      updateDisplay();
      waitClear();
      state = 0;
    } else if (millis() - triggerTime > timeout) {
      state = 0; // Reset on timeout
    }
  } 
  else if (state == 2) {
    if (entryDetected) {
      outCount++;
      if (currentCount > 0) currentCount--;
      updateDisplay();
      waitClear();
      state = 0;
    } else if (millis() - triggerTime > timeout) {
      state = 0; // Reset on timeout
    }
  }
}

void waitClear() {
  // Wait until person completely clears both sensors
  while (digitalRead(irEntryPin) == LOW || digitalRead(irExitPin) == LOW) {
    delay(20);
  }
  delay(150); // Debounce delay
}

void updateDisplay() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(14, 2);
  display.println(F("VISITOR COUNTER"));
  display.drawLine(0, 13, 128, 13, SSD1306_WHITE);

  display.setCursor(4, 20);
  display.print(F("IN : "));
  display.print(inCount);

  display.setCursor(68, 20);
  display.print(F("OUT: "));
  display.print(outCount);

  display.setTextSize(2);
  display.setCursor(4, 42);
  display.print(F("INSIDE:"));
  display.print(currentCount);

  display.display();
}
```

---

## Setup & Calibration Tips
1. **Sensor Spacing:** Mount the two IR sensors **10 cm to 15 cm apart** along the doorframe so a single person does not block both beams simultaneously at first contact, while still triggering them sequentially.
2. **Range Adjustment:** Turn the onboard potentiometer on each IR sensor module clockwise/counter-clockwise to set detection distance (typically **15 cm – 30 cm** depending on doorway width).
3. **Avoid Direct Sunlight:** Infrared sensors can experience interference from direct sunlight; install indoors away from direct sun glare.
