# ATL-ENV-001: AUTOMATED HYDROPONICS SYSTEM

## 1. Project Overview
This Arduino UNO-based educational hydroponics model monitors nutrient-solution pH and operates a DC water pump through a relay on a timed circulation schedule. Water travels through tubing and the hydroponic growing container to support plants without soil.

**Important:** The pump only circulates water. It does not raise or lower pH. If the pH is outside the configured range, the user must check and adjust the solution manually. Automatic chemical dosing is not included.

## 2. Objectives
- Demonstrate soil-free plant cultivation.
- Monitor nutrient-solution pH using an analogue sensor.
- Control a DC water pump using a relay.
- Circulate nutrient solution through tubing.
- Introduce students to sensors, automation and sustainable agriculture.

## 3. Components Required
See `components/components.txt` for the full component list, quantities and functions.

## 4. Circuit Connections

### pH sensor module to Arduino UNO
| Sensor pin | Arduino UNO |
|---|---|
| VCC | 5V only if the sensor board supports 5V |
| GND | GND |
| AO / Analog Out | A0 |

### Relay module to Arduino UNO
| Relay pin | Arduino UNO |
|---|---|
| VCC | 5V if specified for the module |
| GND | GND |
| IN | D7 |

The sample code assumes an active-LOW relay. If your relay is active-HIGH, change `RELAY_ACTIVE_LOW` to `false`.

### DC pump through relay contacts
- External pump-supply positive (+) → relay COM.
- Relay NO → pump positive (+).
- Pump negative (−) → external pump-supply negative (−).

Use a DC supply matching the pump's rated voltage and current. Confirm the relay contact ratings. Use the normally-open (NO) contact so the pump is off when the relay is not energised. Keep all electronics away from water. Do not connect a mains-powered pump to a hobby relay setup unless professionally installed and enclosed.

### Water path
Reservoir/container → pump inlet → tubing → growing channel/container → return tubing → reservoir. Adapt the plumbing to your physical model.

See `circuit-diagram/automated-hydroponics-circuit.png`.

## 5. Working Principle
1. The pH probe measures the nutrient solution.
2. The sensor module sends an analogue voltage to Arduino A0.
3. Arduino calculates an estimated pH using calibration constants.
4. pH readings and status are printed to the Serial Monitor.
5. The relay runs the pump for a configured ON time, then switches it off for a configured OFF time.
6. Nutrient solution circulates through the tubing and growing area.
7. If pH is outside the target range, the user checks and corrects the solution manually.

## 6. Arduino Program
**File:** `code/automated-hydroponics.ino`

The program reads the analogue pH output, reports the pH status and runs a timed pump cycle. It assumes:
- pH sensor AO → A0
- relay IN → D7
- active-LOW relay module
- pump ON for 1 minute and OFF for 9 minutes

These pump timings are demonstration settings, not universal hydroponic recommendations. Change them to suit your setup and never let the pump run dry.

### pH Calibration
The example `PH_SLOPE` and `PH_OFFSET` values are placeholders, not guaranteed values for every sensor. Calibrate with suitable buffer solutions and follow your sensor manufacturer's procedure. With two calibration points:
- Measure the sensor output voltage in a known pH buffer 1.
- Measure the output voltage in a second known pH buffer.
- Calculate slope = (pH2 − pH1) / (V2 − V1).
- Calculate offset = pH1 − (slope × V1).
- Replace the constants in the code.

Rinse and store the probe according to its manufacturer's instructions. Do not rely on uncalibrated readings for plant care.

## 7. Uploading and Testing
1. Assemble the low-voltage circuit with the pump supply disconnected.
2. Open Arduino IDE, select Arduino UNO and the correct COM port.
3. Connect pH sensor AO to A0 and relay IN to D7.
4. Upload `automated-hydroponics.ino`.
5. Open Serial Monitor at 9600 baud.
6. Calibrate the pH sensor and verify its readings.
7. Test relay switching without the pump connected.
8. Connect the correctly rated DC pump supply through COM and NO.
9. Prime the pump/tubing as required and check for leaks.
10. Observe the timed water circulation.

## 8. Safety and Maintenance
- Use a low-voltage DC pump with a correctly rated supply.
- Keep Arduino, relay, connectors and power supplies dry.
- Do not touch electrical connections with wet hands.
- Use insulated connections and secure tubing.
- Never allow the pump to run dry.
- Calibrate and store the pH probe as specified by its manufacturer.
- This model does not measure water level, nutrient concentration or EC.
- The pump does not automatically add nutrients or pH-adjusting chemicals.

## 9. Applications
- ATL and school STEM demonstrations.
- Indoor and home hydroponic gardening.
- pH monitoring demonstrations.
- Introduction to smart agriculture and sustainable growing.

## 10. Future Improvements
Add an OLED/LCD, water-level sensor, temperature sensor, EC sensor, Wi-Fi monitoring, and—only with appropriate engineering safeguards—a separate dosing system.

## 11. Project Folder Structure
```text
ATL-ENV-001-Automated-Hydroponics-System/
├── README.md
├── code/
│   └── automated-hydroponics.ino
├── circuit-diagram/
│   └── automated-hydroponics-circuit.png
├── components/
│   └── components.txt
├── images/
│   └── hydroponics-model-concept.png
├── documentation/
│   └── project-documentation.md
└── videos/
    └── hydroponics-working-animation.gif
```

## 12. Conclusion
The Automated Hydroponics System combines plant science, electronics and programming. It demonstrates pH monitoring and timed water circulation and introduces students to sensor interfacing, relay control and sustainable agriculture.
