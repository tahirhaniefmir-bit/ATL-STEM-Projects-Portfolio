# Automated Night Lamp using Arduino UNO, LDR and Relay

## 1. Project Overview
This project automatically switches a low-voltage LED lamp ON when the surrounding light becomes dim and switches it OFF when the surroundings become bright. An LDR senses ambient light, the Arduino UNO reads the sensor voltage, and a 5 V relay module switches the LED load.

**Safety:** This project documentation uses a low-voltage DC LED load only. Do not connect household AC mains to a breadboard or exposed relay contacts. Mains wiring can cause fatal electric shock and should only be installed by a qualified electrician using a correctly rated, enclosed relay and protected enclosure.

## 2. Components Required
- Arduino UNO
- LDR (light-dependent resistor)
- 10 kΩ resistor (LDR voltage divider)
- 5 V relay module (with driver transistor and flyback protection)
- LED suitable for the chosen low-voltage supply
- 220 Ω resistor (LED current limiting; verify LED/supply ratings)
- Jumper wires
- Low-voltage DC supply suitable for the LED load

## 3. Circuit Connections

### LDR voltage divider
Connect the LDR between Arduino 5V and A0. Connect a 10 kΩ resistor between A0 and GND. The A0 reading will generally be higher in brighter light and lower in darkness.

### Relay module
| Relay module pin | Arduino UNO |
|---|---|
| VCC | 5V |
| GND | GND |
| IN | D8 |

The sketch assumes a common active-LOW relay module. If your module is active-HIGH, change `RELAY_ACTIVE_LEVEL` in the sketch.

### Low-voltage LED load through relay contacts
Use an isolated low-voltage DC supply for the LED load:
- DC supply positive (+) → relay COM
- Relay NO → 220 Ω resistor → LED anode (+)
- LED cathode (−) → DC supply negative (−)

Use the relay's NO (normally open) contact so the LED is OFF when the relay is not energized. Connect the Arduino GND to the relay module GND. Do not connect the external LED supply positive to Arduino 5V.

**LED resistor check:** 220 Ω is a common starting value for a single red LED on a 5 V supply. Confirm the LED forward voltage and current; use an appropriately calculated resistor for other LEDs or supply voltages.

## 4. Software Requirements
- Arduino IDE
- No external Arduino library is required.

## 5. How It Works
1. The LDR and 10 kΩ resistor form a voltage divider.
2. Arduino reads the divider voltage at A0.
3. When the reading falls below the dark threshold, the relay turns ON and closes COM–NO, powering the LED.
4. When the reading rises above the bright threshold, the relay turns OFF.
5. Separate ON and OFF thresholds provide hysteresis and help prevent relay chatter near the switching point.

## 6. Calibration
The sketch starts with `DARK_THRESHOLD = 400` and `BRIGHT_THRESHOLD = 550` as example values only. Observe A0 readings in your actual lighting conditions using the Serial Monitor (9600 baud), then adjust the thresholds. With the stated divider arrangement, brighter conditions generally produce higher readings.

## 7. Upload Instructions
1. Wire the LDR divider and relay module as described.
2. Connect only a low-voltage DC LED load to the relay contacts for initial testing.
3. Open `Automated_Night_Lamp.ino` in Arduino IDE.
4. Select **Tools → Board → Arduino UNO** and the correct port.
5. Upload the sketch and open Serial Monitor at 9600 baud.
6. Cover the LDR to simulate darkness and expose it to light to test switching.

## 8. Troubleshooting
- **Relay never activates:** Check relay module VCC/GND/IN, confirm its trigger polarity, and review A0 readings.
- **Relay clicks repeatedly:** Increase the gap between the dark and bright thresholds.
- **LED does not light:** Check relay COM/NO wiring, LED polarity, resistor, and external low-voltage supply.
- **Readings move in the opposite direction:** Check the LDR and 10 kΩ resistor positions in the divider; adjust threshold logic if using a reversed divider.

## 9. Notes and Safety
Use a relay module designed for 5 V logic, not a bare relay coil connected directly to an Arduino pin. Keep the LED load within the relay contact rating. Never handle exposed mains wiring. Household AC lamp installation requires a qualified electrician and a suitable enclosed, correctly rated assembly.

## 10. Source Code
The Arduino sketch is provided as `Automated_Night_Lamp.ino`.
