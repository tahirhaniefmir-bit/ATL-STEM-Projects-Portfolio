# Streetlight Intensity Control Using Arduino Uno, LDR Sensor and Relay Module

## Project overview
This project uses an LDR (Light Dependent Resistor) to sense ambient light. The Arduino Uno reads the LDR voltage and controls a relay module to switch a streetlight bulb ON when it becomes dark and OFF when it is bright.

**Functionality note:** With a standard single-channel relay, this circuit provides automatic ON/OFF control based on light intensity. It does not smoothly dim or vary the bulb brightness. True dimming requires a compatible dimmer/driver and a suitable control circuit.

## Components
- Arduino Uno
- LDR (photoresistor)
- 10 kΩ resistor (for the LDR voltage divider)
- 5 V, 1-channel relay module compatible with Arduino logic
- Low-voltage DC bulb/lamp for a classroom demonstration
- Suitable low-voltage DC power supply for the bulb
- Breadboard and jumper wires
- USB cable or suitable regulated supply for Arduino

## Wiring

### LDR voltage divider
- One LDR leg → Arduino 5V
- Other LDR leg → Arduino A0
- 10 kΩ resistor from Arduino A0 → GND

This arrangement normally gives a higher analog reading in brighter light and a lower reading in darkness. LDR resistance and wiring variations can affect readings, so calibrate the threshold using the Serial Monitor.

### Relay module
- Relay VCC → Arduino 5V (if the module is a 5 V type)
- Relay GND → Arduino GND
- Relay IN → Arduino D8

### Lamp contacts
For a safe classroom prototype, use a low-voltage DC bulb and a matching low-voltage supply with the relay contacts. Follow the relay module's contact labels and the bulb/supply ratings. Do not connect household mains wiring on a breadboard. Mains voltage can cause fatal electric shock and should only be installed in a proper enclosure by a qualified electrician.

## Arduino code

```cpp
const int LDR_PIN = A0;
const int RELAY_PIN = 8;

// Adjust after observing LDR values in bright light and darkness.
const int DARK_THRESHOLD = 400;

// Many relay modules are active LOW. Change these if your module is active HIGH.
const int RELAY_ON = LOW;
const int RELAY_OFF = HIGH;

void setup() {
  Serial.begin(9600);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF); // Keep lamp OFF at startup
}

void loop() {
  int lightValue = analogRead(LDR_PIN);

  Serial.print("LDR reading: ");
  Serial.println(lightValue);

  // With the wiring shown above, lower readings usually mean darker conditions.
  if (lightValue < DARK_THRESHOLD) {
    digitalWrite(RELAY_PIN, RELAY_ON);
    Serial.println("Dark: streetlight ON");
  } else {
    digitalWrite(RELAY_PIN, RELAY_OFF);
    Serial.println("Bright: streetlight OFF");
  }

  delay(500);
}
```

## How it works
1. The LDR changes resistance according to the amount of light falling on it.
2. The LDR and 10 kΩ resistor form a voltage divider connected to Arduino A0.
3. Arduino reads the analog value (0–1023) and compares it with `DARK_THRESHOLD`.
4. When the reading is below the threshold, the Arduino activates the relay and turns the lamp ON.
5. When the reading is at or above the threshold, the relay turns the lamp OFF.

## Calibration
1. Upload the code and open Serial Monitor at 9600 baud.
2. Record the LDR reading in bright daylight and in the darkness/shade where the lamp should turn ON.
3. Choose a threshold between those readings.
4. If your readings increase in darkness instead of decreasing, reverse the comparison in the `if` statement (use `lightValue > DARK_THRESHOLD`).
5. If the relay operates in reverse, change `RELAY_ON` and `RELAY_OFF` to match the relay module's active level.

## Troubleshooting
- **Relay does not click:** Check relay VCC, GND, IN wiring, supply requirements, and whether the module is active LOW or active HIGH.
- **Lamp always ON/OFF:** Check the LDR divider wiring and calibrate `DARK_THRESHOLD`.
- **Readings fluctuate:** Secure the LDR, avoid direct lamp glare, and consider averaging several readings.
- **Arduino resets:** Ensure the relay/lamp supply is appropriate and avoid powering a high-current lamp from the Arduino 5 V pin.

## Limitations and safety
- A relay switches a lamp ON/OFF; it does not provide continuous brightness adjustment.
- The example assumes the LDR divider is wired as described. Different divider arrangements reverse the reading trend.
- Use a low-voltage lamp for student demonstrations.
- Never expose mains terminals. Mains-powered streetlight wiring must be handled by a qualified electrician using correctly rated, enclosed equipment.

## Conclusion
The project demonstrates automatic streetlight switching using ambient-light sensing. The LDR detects the light level, the Arduino makes the control decision, and the relay switches the lamp.
