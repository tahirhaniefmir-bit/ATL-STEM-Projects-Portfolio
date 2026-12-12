# Water Quality Tester Using Arduino Uno

## 1. Project Overview

The Water Quality Tester is an Arduino Uno-based monitoring project that reads an analog turbidity sensor, an analog-output metal-sensor module, and a DHT11 temperature and humidity sensor. The readings are displayed on a 0.96-inch I2C OLED display and sent to the Serial Monitor.

The system provides basic sensor readings for demonstration and preliminary observation. It is not a certified water-testing instrument.

## 2. Objectives

- Measure the output of a turbidity sensor.
- Read the analog output of a metal-sensor module.
- Measure surrounding air temperature and humidity using a DHT11.
- Display readings on a 128 × 64 I2C OLED.
- Send sensor readings to the Arduino Serial Monitor.
- Demonstrate how multiple sensors can be connected to an Arduino monitoring system.

## 3. Components Required

See the separate `COMPONENT_LIST.md` file for the component list and quantities.

## 4. Circuit Connections

### Arduino Uno pin connections

| Component | Pin | Arduino Uno |
|---|---|---|
| Turbidity sensor | Analog output (AO) | A0 |
| Turbidity sensor | VCC | According to module specification |
| Turbidity sensor | GND | GND |
| Metal-sensor module | Analog output (AO) | A1 |
| Metal-sensor module | VCC | According to module specification |
| Metal-sensor module | GND | GND |
| DHT11 | DATA | D3 |
| DHT11 | VCC | According to sensor/module specification |
| DHT11 | GND | GND |
| OLED display | SDA | A4 |
| OLED display | SCL | A5 |
| OLED display | VCC | According to display-module specification |
| OLED display | GND | GND |

All modules must share a common GND. Check each module's voltage and output limits before connecting it to the Arduino. Do not connect an analog output that can exceed the Arduino Uno's permitted analog-input voltage.

## 5. Working Principle

1. The turbidity sensor produces an analog signal related to the optical properties of the sample.
2. The Arduino reads this signal through analog pin A0.
3. The metal-sensor module provides an analog output that the Arduino reads through A1.
4. The DHT11 measures surrounding air temperature and relative humidity through digital pin D3.
5. Every two seconds, the Arduino updates the sensor readings.
6. The OLED displays the estimated turbidity percentage, raw turbidity reading, metal-sensor raw reading, temperature, and humidity.
7. The same readings are printed to the Serial Monitor at 9600 baud.

## 6. Turbidity Estimate

The program converts the raw turbidity reading into an approximate percentage using:

```cpp
int turbidityPercent = map(turbidityValue, 800, 300, 0, 100);
turbidityPercent = constrain(turbidityPercent, 0, 100);
```

This percentage is only a scaled display value based on the selected endpoints. It is not a calibrated turbidity measurement in NTU, and the direction and endpoints must be checked for the exact sensor and tested water samples. Calibrate the sensor against appropriate reference standards if quantitative measurements are required.

## 7. Metal Sensor Note

The code reads the analog output of the metal-sensor module and displays its raw ADC value. The exact sensor model and target metal are not specified, so the reading cannot be interpreted as a metal concentration or as proof that water is safe. A sensor-specific calibration procedure and suitable reference method are required for meaningful concentration measurements.

## 8. Temperature and Humidity Note

The DHT11 measures the temperature and relative humidity of the air around the sensor. It does not measure water temperature when simply mounted outside the water. For water-temperature measurement, use a suitable waterproof temperature probe, such as a properly interfaced DS18B20 probe.

## 9. Software Requirements

- Arduino IDE
- Adafruit GFX Library
- Adafruit SSD1306 Library
- DHT sensor library by Adafruit
- Adafruit Unified Sensor library, if required by the installed DHT library
- Wire library (included with the Arduino environment)

## 10. How to Run the Project

1. Assemble the circuit according to the connection table.
2. Install the required libraries in Arduino IDE.
3. Confirm the OLED I2C address. The supplied code uses `0x3C`; some displays use a different address.
4. Confirm the OLED dimensions are 128 × 64.
5. Select Arduino Uno and the correct port in Arduino IDE.
6. Upload the supplied program.
7. Open Serial Monitor and set the baud rate to 9600.
8. Observe the readings on the OLED and Serial Monitor.
9. Test the turbidity sensor using appropriate sample handling and calibrate it for the intended use.

## 11. Applications

- Educational water-monitoring demonstrations
- Basic turbidity-sensor experiments
- Sensor interfacing and data-display projects
- Preliminary observation of sensor output changes
- Arduino-based environmental monitoring prototypes

## 12. Limitations and Safety

- This prototype does not certify drinking-water quality or establish that water is safe.
- Turbidity percentage is an uncalibrated scaled value, not NTU.
- The metal-sensor reading is a raw analog value unless the exact sensor is identified and calibrated.
- DHT11 readings describe surrounding air, not water.
- Sensor readings can vary with supply voltage, wiring, temperature, sample conditions, and sensor age.
- Do not immerse electronic modules unless they are specifically designed and rated for immersion.
- Use appropriate electrical isolation and safe handling when testing liquid samples.
- Follow the manufacturer's voltage limits for all modules.

## 13. Future Improvements

- Add calibration using known turbidity standards and display NTU when supported by the sensor.
- Identify and calibrate a suitable metal-ion sensor for a defined target.
- Add a waterproof temperature probe to measure water temperature.
- Add data logging to an SD card.
- Add an RTC module to timestamp readings.
- Add wireless data transmission for remote monitoring.
- Add alarms for user-defined sensor thresholds after calibration.

## 14. Conclusion

The Water Quality Tester demonstrates how an Arduino Uno can collect readings from turbidity and analog sensor modules, measure ambient temperature and humidity, and display the results on an OLED screen. It is suitable as an educational prototype. Accurate water-quality assessment requires sensor-specific calibration and appropriate validated testing methods.
