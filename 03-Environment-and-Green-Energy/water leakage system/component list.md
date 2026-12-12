# COMPONENT LIST
# Water Leakage Detection System

**Project ID:** ATL-007

**Category:** Smart Home and Automation

## 1. Hardware Components

| S. No. | Component Name | Quantity | Purpose |
|---|---|---:|---|
| 1 | Arduino UNO | 1 | Main microcontroller |
| 2 | Water Sensor Module | 1 | Detects the presence of water |
| 3 | Red LED | 1 | Provides visual leakage warning |
| 4 | 220Ω Resistor | 1 | Limits current through the LED |
| 5 | Buzzer | 1 | Produces an audible alert |
| 6 | Jumper Wires | As required | Connects the components |
| 7 | Breadboard | 1, if required | Provides a prototyping platform |
| 8 | USB Cable | 1 | Programming and power supply |

## 2. Main Component Functions

### Arduino UNO
Acts as the main controller. It reads the water sensor value and controls the LED and buzzer.

### Water Sensor
Detects water and provides an analog signal to the Arduino through pin A1.

### Red LED
Turns ON when the sensor reading exceeds the programmed threshold.

### 220Ω Resistor
Limits current through the LED and protects it from excessive current.

### Buzzer
Produces an audible warning when water is detected.

### Jumper Wires
Provide electrical connections between the Arduino and the components.

## 3. Pin Connections

| Component | Arduino UNO Pin |
|---|---|
| Water Sensor VCC | 5V, if supported |
| Water Sensor GND | GND |
| Water Sensor Signal | A1 |
| Red LED Anode (+) | D2 through 220Ω resistor |
| Red LED Cathode (-) | GND |
| Buzzer Positive (+) | D3 |
| Buzzer Negative (-) | GND |

## 4. Software Requirements

- Arduino IDE
- Arduino UNO Board Package
- Arduino C/C++ Programming Language
- Serial Monitor for observing sensor readings

## 5. Working Sequence

1. The water sensor monitors the surrounding area.
2. Arduino reads the analog sensor value from A1.
3. The reading is compared with the threshold value of 300.
4. If the reading is above 300, the red LED and buzzer turn ON.
5. If the reading is 300 or below, both outputs turn OFF.
6. Sensor readings are displayed in the Serial Monitor.

## 6. Important Notes

1. The threshold value of 300 is a starting value and may need calibration.
2. Check the sensor module's voltage rating before connecting it to 5V.
3. Keep the Arduino and other electronic components away from water.
4. Use the 220Ω resistor in series with the LED.
5. If the buzzer draws more current than an Arduino pin can safely provide, use a transistor driver.
6. The basic system provides a local alert and does not automatically stop water flow.