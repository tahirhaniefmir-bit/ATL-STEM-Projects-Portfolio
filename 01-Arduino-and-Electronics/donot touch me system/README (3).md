# DON'T TOUCH ME SYSTEM

**Developed by Er. Tahir**  
**Documented by Er. Tahir**

An Arduino Uno-based touch alert prototype that uses a KY-036 metal touch sensor module to activate an LED and buzzer when contact is detected at the sensor plate.

## Project Overview

The KY-036 module provides a digital output that is read by the Arduino Uno. When the output reaches the configured trigger level, the Arduino turns on the LED and buzzer. When the sensor returns to its idle state, both indicators turn off.

> **Note:** This project detects contact/touch at the KY-036 sensing plate. It is not a long-range proximity detector or a certified security or personal-safety system.

## Components Required

| Component | Quantity | Purpose |
|---|---:|---|
| Arduino Uno | 1 | Main controller |
| KY-036 metal touch sensor module | 1 | Detects touch/contact |
| Active buzzer | 1 | Audible alert |
| LED | 1 | Visual alert |
| 220 Ω resistor | 1 | Limits LED current |
| Breadboard | 1 | Circuit assembly |
| Jumper wires | As required | Connections |
| USB cable / 5 V USB supply | 1 | Arduino power |

## Circuit Connections

| Component pin | Arduino Uno |
|---|---|
| KY-036 VCC | 5V |
| KY-036 GND | GND |
| KY-036 DO | D2 |
| KY-036 AO | Not used |
| Buzzer positive (+) | D8 |
| Buzzer negative (−) | GND |
| LED anode (long leg) | D9 through a 220 Ω resistor |
| LED cathode (short leg) | GND |

Connect all grounds together. Check the pin labels on your particular KY-036 board before powering the circuit.

## Working Principle

1. The KY-036 sensing plate detects contact.
2. The module's comparator produces a digital signal according to its threshold setting.
3. Arduino reads the digital output on pin D2.
4. When the signal matches the configured trigger level, the LED and buzzer turn on.
5. When the signal returns to the idle level, the LED and buzzer turn off.

Many KY-036 modules use an active-LOW digital output, but module variants and adjustment can differ. If the output works in reverse, change `TRIGGER_LEVEL` from `LOW` to `HIGH` in the sketch and test again.

## Arduino Code

```cpp
/*
  DON'T TOUCH ME SYSTEM
  Developed by Er. Tahir
  Documented by Er. Tahir

  KY-036 digital output (DO) -> D2
  Active buzzer             -> D8
  LED (through 220 ohm)     -> D9
*/

const byte SENSOR_PIN = 2;
const byte BUZZER_PIN = 8;
const byte LED_PIN = 9;

// Many KY-036 modules provide an active-LOW digital output.
// If your module behaves in reverse, change LOW to HIGH here.
const byte TRIGGER_LEVEL = LOW;

void setup() {
  pinMode(SENSOR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);

  Serial.begin(9600);
  Serial.println("DON'T TOUCH ME SYSTEM - Ready");
}

void loop() {
  int sensorState = digitalRead(SENSOR_PIN);

  if (sensorState == TRIGGER_LEVEL) {
    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(LED_PIN, HIGH);
    Serial.println("ALERT: TOUCH DETECTED!");
  } else {
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
    Serial.println("System safe - no touch detected");
  }

  delay(150);
}
```

## Setup and Testing

1. Disconnect USB power before wiring the circuit.
2. Connect the components according to the connection table.
3. Open the Arduino IDE and select the correct Arduino Uno board and port.
4. Upload the code.
5. Open Serial Monitor and set the baud rate to **9600**.
6. Adjust the KY-036 module's potentiometer gradually until the digital output responds reliably to touch.
7. Touch the sensing plate and check that the LED and buzzer activate.
8. Stop touching the plate and check that both turn off.

## Expected Output

- **Touch detected:** LED ON, buzzer ON, and `ALERT: TOUCH DETECTED!` appears in Serial Monitor.
- **No touch detected:** LED OFF, buzzer OFF, and `System safe - no touch detected` appears in Serial Monitor.

## Troubleshooting

- **LED and buzzer remain ON:** Adjust the KY-036 potentiometer. Check whether the module output is active-LOW or active-HIGH and set `TRIGGER_LEVEL` accordingly.
- **No response:** Check VCC, GND, and DO-to-D2 wiring. Confirm that the sensor module is powered.
- **LED does not glow:** Check LED polarity and the 220 Ω series resistor.
- **Buzzer does not sound:** Check its polarity and confirm that it is an active buzzer. A passive buzzer may require a `tone()` signal instead of a steady HIGH.
- **Unstable triggering:** Check for loose wires and adjust the threshold gradually.

## Safety Notes

- Disconnect power before changing circuit connections.
- Always use a current-limiting resistor with the LED.
- Ensure the buzzer is compatible with the Arduino output current. Use a transistor driver if it requires more current than an Arduino pin can safely supply.
- This is an educational prototype, not a certified security or personal-protection device.

---

**Developed by Er. Tahir**  
**Documented by Er. Tahir**
