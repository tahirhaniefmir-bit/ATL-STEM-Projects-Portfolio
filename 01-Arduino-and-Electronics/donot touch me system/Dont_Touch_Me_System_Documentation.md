# DON'T TOUCH ME SYSTEM

**Developed by E R Tahir**  
**Documented by E R Tahir**

## 1. Project overview
The Don't Touch Me System is a simple Arduino-based contact alert prototype. It uses a KY-036 metal touch sensor module to detect contact at its sensing plate. When the module's digital output reaches its trigger state, the Arduino switches on an LED and buzzer. When the trigger is no longer present, both alerts switch off.

> **Important:** The KY-036 is commonly sold as a touch/sensor module. It detects contact at its sensing plate; it is not a reliable long-range proximity detector and should not be treated as a personal safety or anti-tamper security device.

## 2. Objectives
- Demonstrate sensor input and digital output control using Arduino Uno.
- Provide simultaneous visual and audible alerts.
- Introduce basic circuit assembly, testing, and threshold adjustment.

## 3. Components required

| Component | Quantity | Purpose |
|---|---:|---|
| Arduino Uno | 1 | Main controller |
| KY-036 metal touch sensor module | 1 | Input sensor |
| Active buzzer | 1 | Audible alert |
| LED | 1 | Visual alert |
| 220 Ω resistor | 1 | LED current limiting |
| Breadboard | 1 | Assembly |
| Jumper wires | 1 | Assembly |
| USB cable / 5 V USB supply | 1 | Power |

## 4. Connections

| KY-036 / Component pin | Arduino Uno connection |
|---|---|
| KY-036 VCC | 5V |
| KY-036 GND | GND |
| KY-036 DO | D2 |
| KY-036 AO | Not required for this digital-output version |
| Buzzer positive (+) | D8 |
| Buzzer negative (−) | GND |
| LED anode (long leg) | D9 through a 220 Ω resistor |
| LED cathode (short leg) | GND |

Use a common GND. Check the labels on your particular KY-036 board before powering it. The module's onboard potentiometer adjusts its digital trigger threshold.

## 5. Working principle
1. The KY-036 sensing plate detects contact.
2. Its onboard comparator produces a digital signal according to the threshold setting.
3. Arduino reads the signal on D2.
4. When the signal matches the configured trigger level, Arduino turns on the LED and buzzer.
5. When the signal returns to the idle level, the LED and buzzer turn off.

Many KY-036 boards have an active-LOW digital output, but module variants and adjustment can differ. If the alert stays on at idle or activates in reverse, change `TRIGGER_LEVEL` from `LOW` to `HIGH` in the sketch and test again.

## 6. Arduino program

```cpp
/*
  DON'T TOUCH ME SYSTEM
  Developed by E R Tahir
  Documented by E R Tahir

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

## 7. Assembly and testing
1. Switch off USB power while wiring.
2. Connect the KY-036, buzzer, and LED as shown in the connection table.
3. Upload the program to the Arduino Uno.
4. Open Serial Monitor at **9600 baud**.
5. Adjust the KY-036 potentiometer slowly until the digital output changes reliably when the sensing plate is touched.
6. Touch the sensing plate and confirm that the LED and buzzer activate.
7. Remove contact and confirm that both alerts turn off.

## 8. Expected result
- **Contact detected:** LED ON, buzzer ON, and an alert message appears in Serial Monitor.
- **No contact:** LED OFF, buzzer OFF, and a safe/idle message appears.

## 9. Troubleshooting
- **Alert is always ON:** Adjust the potentiometer; check whether the module is active-LOW or active-HIGH and set `TRIGGER_LEVEL` accordingly.
- **No response:** Check VCC, GND, and DO-to-D2 wiring; confirm the sensor board's power indicator is on.
- **LED does not glow:** Check LED polarity and the series resistor.
- **Buzzer does not sound:** Check buzzer polarity and whether it is an active buzzer. A passive buzzer may need a tone signal rather than a steady HIGH.
- **Unstable triggering:** Recheck wiring, adjust the threshold gradually, and avoid loose connections.

## 10. Safety and limitations
- Disconnect power before changing wiring.
- Do not connect an LED directly to an Arduino pin without a current-limiting resistor.
- Use a buzzer that is compatible with the Arduino's output current; use a transistor driver for a buzzer that draws more current than a GPIO pin can safely provide.
- This is an educational demonstration, not a certified security or personal-protection system.

---
**Developed by E R Tahir**  
**Documented by E R Tahir**
