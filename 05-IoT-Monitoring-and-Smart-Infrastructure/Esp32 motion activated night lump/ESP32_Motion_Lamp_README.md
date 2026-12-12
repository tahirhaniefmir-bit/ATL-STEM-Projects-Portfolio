# ESP32 Motion-Activated Lamp

## Project overview
This project switches a lamp ON automatically when **both** conditions are true:
1. The room is dark, as measured by an LDR light sensor.
2. The PIR motion sensor detects a person.

When motion stops, the lamp remains ON for a short hold time (30 seconds by default), then switches OFF. If the room becomes bright, the lamp switches OFF even if motion is detected.

## Components
- ESP32 development board
- PIR motion sensor (for example, HC-SR501)
- LDR / photoresistor
- 10 kΩ resistor for the LDR voltage divider
- 3.3 V-compatible relay module, suitable for the lamp load
- Lamp and suitable power supply
- Breadboard, jumper wires, and a suitable enclosure

## Wiring (low-voltage control side)
| Component | Pin | ESP32 connection |
|---|---|---|
| PIR sensor | VCC | 5V/VIN or the voltage specified for your PIR module |
| PIR sensor | GND | GND |
| PIR sensor | OUT | GPIO 27 |
| LDR divider | LDR leg 1 | 3V3 |
| LDR divider | LDR leg 2 | GPIO 34 (ADC node) |
| 10 kΩ resistor | One leg | GPIO 34 (same ADC node) |
| 10 kΩ resistor | Other leg | GND |
| Relay module | IN | GPIO 26 |
| Relay module | VCC | Supply specified by relay module; use a 3.3 V logic-compatible input |
| Relay module | GND | ESP32 GND (common ground on the control side) |

**Important:** ESP32 GPIO pins are 3.3 V logic and are not 5 V tolerant. Never connect 5 V to GPIO 27, GPIO 26, or GPIO 34. Confirm the relay input is compatible with 3.3 V logic. Relay modules may be active-LOW or active-HIGH; the code below assumes active-LOW.

## How the LDR divider works
Connect the LDR from 3V3 to the GPIO 34 junction, and a 10 kΩ resistor from that junction to GND. In this arrangement the ADC reading generally falls as the room gets darker. The threshold is adjustable in the code.

## Arduino IDE setup
1. Install the ESP32 board support package in Arduino IDE.
2. Select the correct ESP32 board and COM port.
3. Upload the code below.
4. Open Serial Monitor at 115200 baud.
5. Observe the LDR reading in bright and dark conditions, then adjust `DARK_THRESHOLD` for your room.

## ESP32 code
```cpp
#include <Arduino.h>

// ESP32 pin connections
const int PIR_PIN   = 27;  // PIR OUT
const int LDR_PIN   = 34;  // LDR divider midpoint (ADC input only)
const int RELAY_PIN = 26;  // Relay IN

// Many relay modules are active LOW. Change these if your module is active HIGH.
const int RELAY_ON  = LOW;
const int RELAY_OFF = HIGH;

// Calibrate this value using Serial Monitor in your actual room.
// With LDR connected to 3.3V and a 10k resistor from the midpoint to GND,
// the ADC reading normally becomes LOWER as the room gets darker.
const int DARK_THRESHOLD = 1500;  // ESP32 ADC range is typically 0-4095

// Keep the lamp on briefly after motion stops to avoid rapid switching.
const unsigned long HOLD_TIME_MS = 30000UL; // 30 seconds

unsigned long lastMotionTime = 0;
bool lampIsOn = false;

void setLamp(bool on) {
  digitalWrite(RELAY_PIN, on ? RELAY_ON : RELAY_OFF);
  lampIsOn = on;
}

void setup() {
  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  setLamp(false);

  analogReadResolution(12); // 0-4095 on common ESP32 Arduino cores
  Serial.println("ESP32 Motion Lamp started");
}

void loop() {
  int ldrValue = analogRead(LDR_PIN);
  bool isDark = (ldrValue < DARK_THRESHOLD);
  bool motionDetected = (digitalRead(PIR_PIN) == HIGH);

  if (motionDetected) {
    lastMotionTime = millis();
  }

  bool motionRecentlyDetected =
      (lastMotionTime != 0) && (millis() - lastMotionTime < HOLD_TIME_MS);

  // Lamp is ON only when it is dark and motion is currently/recently detected.
  bool shouldLampBeOn = isDark && motionRecentlyDetected;
  setLamp(shouldLampBeOn);

  Serial.print("LDR: ");
  Serial.print(ldrValue);
  Serial.print(" | Dark: ");
  Serial.print(isDark ? "YES" : "NO");
  Serial.print(" | Motion: ");
  Serial.print(motionDetected ? "YES" : "NO");
  Serial.print(" | Lamp: ");
  Serial.println(lampIsOn ? "ON" : "OFF");

  delay(100);
}
```

## Calibration and testing
1. Test the LDR alone and note its readings in bright and dark conditions.
2. Set `DARK_THRESHOLD` between those readings. If the lamp behaves in reverse, check the divider wiring and threshold.
3. Allow the PIR sensor to warm up after power-on; many PIR modules need roughly 30–60 seconds.
4. Test motion in a bright room: lamp should remain OFF.
5. Test motion in a dark room: lamp should turn ON.
6. Leave the room: lamp should turn OFF after the 30-second hold time.

## Safety
- The relay's contact rating must be suitable for the lamp's voltage, current, and inrush current.
- **Mains AC wiring is hazardous. Do not wire exposed mains on a breadboard.** Use a properly rated enclosed relay module, insulated terminals, strain relief, and an appropriate fuse/protection. Have the mains side wired and checked by a qualified electrician.
- The ESP32 and low-voltage sensor circuit must remain isolated from mains wiring.
- For a school demonstration, a low-voltage DC lamp is the safer option.

## Working principle
The ESP32 continuously reads the PIR output and LDR analog value. It energizes the relay only when the room is dark and motion has been detected within the hold-time window. After motion stops and the hold time expires, the relay is de-energized and the lamp turns OFF.
