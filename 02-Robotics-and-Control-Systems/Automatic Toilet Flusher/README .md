# Automatic Toilet Flusher Using Arduino Uno

## 1. Project Overview
This project uses an Arduino Uno, an IR proximity/obstacle sensor, and a servo motor to operate an existing toilet flush lever or button automatically after a user leaves.

**Important:** The servo activates the toilet's existing flush mechanism. It does not directly clean or disinfect the commode.

## 2. Working Principle
1. The IR sensor detects a seated person.
2. The Arduino records that the toilet has become occupied.
3. When the person leaves, the sensor reports an empty area.
4. If the area remains empty for the configured confirmation time, the Arduino moves the servo to operate the flush lever.
5. The servo returns to its rest position. The system waits for a new occupancy event before flushing again.

Many IR modules output LOW when an object is detected, but output polarity varies. Test your module and set `OCCUPIED_LEVEL` correctly.

## 3. Components

| Component | Quantity | Purpose |
|---|---:|---|
| Arduino Uno | 1 | Main controller |
| IR obstacle/proximity sensor | 1 | Detects presence and absence |
| Servo motor with suitable torque | 1 | Operates the existing flush lever/button |
| Regulated 5 V servo supply | 1 | Powers the servo |
| USB cable / Arduino supply | 1 | Powers and programs the Uno |
| Jumper wires | As needed | Electrical connections |
| Mounting bracket and linkage | 1 set | Couples servo to flush control |
| Breadboard / terminal board | 1 | Prototype wiring |
| Optional LED and 220 Ω resistor | 1 each | Status indication |

## 4. Circuit Connections

### IR sensor
| Sensor pin | Arduino Uno |
|---|---|
| VCC | 5V, only if the module is rated for 5 V |
| GND | GND |
| OUT | D2 |

### Servo motor
| Servo wire | Connection |
|---|---|
| Signal (usually orange/yellow) | D9 |
| Positive (usually red) | External regulated 5 V supply positive |
| Ground (usually brown/black) | External supply GND |

**Important power note:** Do not power a loaded servo from the Arduino 5 V pin. Use a regulated supply sized for the servo's voltage and current requirements. Connect the external supply GND to Arduino GND (common ground). Verify wire colors and voltage ratings for your actual servo.

### Optional status LED
Arduino D13 → 220 Ω resistor → LED anode (+); LED cathode (−) → GND.

## 5. Arduino Code

The standard `Servo` library is normally included with the Arduino IDE.

```cpp
#include <Servo.h>

const byte IR_PIN = 2;
const byte SERVO_PIN = 9;
const byte STATUS_LED = 13;

// Common setting: LOW means object detected.
// Change to HIGH if your sensor behaves the other way.
const byte OCCUPIED_LEVEL = LOW;

const int SERVO_REST_ANGLE = 0;   // Calibrate for your linkage
const int SERVO_FLUSH_ANGLE = 75; // Calibrate for your flush lever

const unsigned long VACANT_CONFIRM_MS = 3000UL;
const unsigned long FLUSH_HOLD_MS = 900UL;

Servo flushServo;
bool wasOccupied = false;
bool vacancyTiming = false;
unsigned long vacancyStart = 0;

bool isOccupied() {
  return digitalRead(IR_PIN) == OCCUPIED_LEVEL;
}

void performFlush() {
  digitalWrite(STATUS_LED, HIGH);
  flushServo.write(SERVO_FLUSH_ANGLE);
  delay(FLUSH_HOLD_MS);
  flushServo.write(SERVO_REST_ANGLE);
  delay(500);
  digitalWrite(STATUS_LED, LOW);
}

void setup() {
  pinMode(IR_PIN, INPUT);
  pinMode(STATUS_LED, OUTPUT);
  flushServo.attach(SERVO_PIN);
  flushServo.write(SERVO_REST_ANGLE);
  delay(1000);
}

void loop() {
  bool occupiedNow = isOccupied();

  if (occupiedNow) {
    wasOccupied = true;
    vacancyTiming = false;
  } else if (wasOccupied) {
    if (!vacancyTiming) {
      vacancyTiming = true;
      vacancyStart = millis();
    }

    if (millis() - vacancyStart >= VACANT_CONFIRM_MS) {
      performFlush();
      wasOccupied = false;      // One flush per occupancy cycle
      vacancyTiming = false;
    }
  }

  delay(50);
}
```

## 6. Setup and Calibration
1. Test the sensor output with a person-sized target at the intended seated position and after it moves away.
2. Confirm the sensor's detected-state output and set `OCCUPIED_LEVEL` to LOW or HIGH accordingly.
3. Aim the sensor so it detects the seated user reliably, without being triggered by the lid, door, or nearby movement.
4. Test the servo and linkage away from water first. Adjust `SERVO_REST_ANGLE` and `SERVO_FLUSH_ANGLE` so the servo moves the flush control without binding.
5. Increase `VACANT_CONFIRM_MS` if the sensor briefly loses detection while someone is still seated.
6. Verify that one sit-and-leave cycle causes exactly one flush.

## 7. Safety and Limitations
- Protect the electronics from splashes and condensation using a suitable enclosure, cable glands, and strain relief.
- Use an appropriately rated isolated low-voltage supply. Keep mains wiring away from wet areas and follow local electrical codes.
- A basic IR obstacle sensor is not a safety-rated occupancy detector. Sunlight, dark clothing, reflective surfaces, distance, and alignment can affect readings.
- A single sensor can falsely report that the toilet is empty. Test carefully and retain a manual flush option. A more reliable occupancy sensor arrangement may be needed for real-world use.
- Select a servo with sufficient torque and a safe mechanical linkage. Do not force or permanently modify plumbing components.
- This is an educational prototype, not a certified plumbing or sanitary product.

## 8. Troubleshooting

| Problem | Checks |
|---|---|
| Flushes while person is seated | Check sensor alignment/polarity; increase vacancy delay |
| Does not flush after person leaves | Check sensor OUT, servo signal, servo supply, and common ground |
| Servo jitters or Uno resets | Use a separate regulated servo supply with adequate current |
| Servo moves but does not flush | Adjust bracket/linkage/angles; check torque; avoid forcing lever |
| Flush repeats | Confirm the sketch resets the occupancy state after a flush |

## 9. Possible Improvements
- Add a manual flush button.
- Use a second sensor or a more reliable occupancy sensor.
- Add adjustable vacancy timing.
- Add a display or buzzer for status and fault indication.
- Design a splash-resistant enclosure and adjustable servo bracket.

## 10. Summary
The Arduino detects an occupied-to-vacant transition. After the area remains vacant for the confirmation period, it commands one servo flush action and then waits for the next occupancy cycle.
