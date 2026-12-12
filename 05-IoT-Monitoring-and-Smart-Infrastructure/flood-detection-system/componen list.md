# COMPONENT LIST
# Flood Detection System

**Project ID:** ATL-009

**Category:** Smart Home and Automation

## 1. Hardware Components

| S. No. | Component Name | Quantity | Purpose |
|---|---|---:|---|
| 1 | Arduino UNO | 1 | Main microcontroller |
| 2 | Analog Water-Level Sensor | 1 | Detects and measures water level |
| 3 | Green LED | 1 | Indicates low water level |
| 4 | Yellow LED | 1 | Indicates medium water level |
| 5 | Blue LED | 1 | Indicates high water level |
| 6 | Red LED | 1 | Indicates peak water level |
| 7 | 220Ω Resistor | 4 | Limits current through the LEDs |
| 8 | Buzzer | 1 | Provides an audible warning at peak level |
| 9 | Jumper Wires | As required | Electrical connections |
| 10 | Breadboard | 1 | Circuit prototyping |
| 11 | USB Cable | 1 | Programming and power supply |

## 2. Main Component Functions

### Arduino UNO
Acts as the main controller. It reads the analog water-level sensor and controls the four LEDs and buzzer.

### Analog Water-Level Sensor
Detects water and provides an analog output to Arduino pin A0.

### Green LED
Indicates the low-water-level condition.

### Yellow LED
Turns ON along with the green LED when the water level reaches the medium stage.

### Blue LED
Turns ON along with the green and yellow LEDs when the water level reaches the high stage.

### Red LED
Turns ON when the sensor reading reaches the peak-water-level threshold.

### 220Ω Resistors
Limit current through the LEDs and protect them from excessive current.

### Buzzer
Provides an audible warning when the sensor reading reaches 650 or above.

### Jumper Wires
Provide electrical connections between the Arduino and the other components.

### Breadboard
Provides a platform for assembling and testing the circuit.

## 3. Pin Connections

| Component | Arduino UNO Pin |
|---|---|
| Water Sensor VCC | 5V, if supported |
| Water Sensor GND | GND |
| Water Sensor Analog Output | A0 |
| Green LED Anode (+) | D3 through 220Ω resistor |
| Yellow LED Anode (+) | D4 through 220Ω resistor |
| Blue LED Anode (+) | D5 through 220Ω resistor |
| Red LED Anode (+) | D6 through 220Ω resistor |
| LED Cathodes (-) | GND |
| Buzzer Positive (+) | D7 |
| Buzzer Negative (-) | GND |

## 4. Water-Level Thresholds

| Sensor Reading | Indication |
|---|---|
| Below 200 | Low water level |
| 200 to below 400 | Medium water level |
| 400 to below 650 | High water level |
| 650 and above | Peak water level and buzzer alert |

## 5. Software Requirements

- Arduino IDE
- Arduino UNO Board Package
- Arduino C/C++ Programming Language
- Serial Monitor for observing sensor readings

## 6. Working Sequence

1. The water-level sensor detects water.
2. Arduino reads the analog value through A0.
3. The sensor reading is compared with the programmed thresholds.
4. The green LED indicates the low-water stage.
5. The green and yellow LEDs indicate the medium stage.
6. The green, yellow, and blue LEDs indicate the high stage.
7. All four LEDs and the buzzer activate at the peak stage.
8. Sensor readings and status messages are displayed in the Serial Monitor.

## 7. Important Notes

1. The threshold values are starting values based on the supplied program.
2. Calibrate the sensor using actual readings before using the system.
3. Use one 220Ω resistor for each LED.
4. Check the water sensor's voltage requirements before connecting it.
5. Keep the Arduino and other electronic components away from water.
6. Use a transistor driver if the buzzer requires more current than an Arduino pin can safely provide.
7. The project is an educational flood-monitoring prototype and should not be used as a certified flood-warning system.