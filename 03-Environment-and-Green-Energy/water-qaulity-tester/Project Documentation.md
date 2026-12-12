# WATER QUALITY TESTER USING ARDUINO UNO

## 1. Introduction

The Water Quality Tester is an Arduino-based project designed to monitor selected water-related sensor readings. It uses a turbidity sensor, an analog-output metal-sensor module, and a DHT11 temperature and humidity sensor.

The Arduino Uno collects the sensor readings and displays the information on a 0.96-inch OLED display. The readings are also sent to the Serial Monitor.

## 2. Objectives

- Monitor turbidity sensor readings.
- Read analog output from a metal-sensor module.
- Measure surrounding temperature and humidity.
- Display readings on an OLED screen.
- Send sensor data to the Serial Monitor.
- Develop a basic water-monitoring prototype.

## 3. Components Required

Refer to the separate component list file.

## 4. Circuit Connections

- Turbidity sensor AO → Arduino A0
- Metal sensor AO → Arduino A1
- DHT11 DATA → Arduino D3
- OLED SDA → Arduino A4
- OLED SCL → Arduino A5
- All VCC pins → Suitable supply voltage
- All GND pins → Common GND

## 5. Working Principle

1. The turbidity sensor detects changes in the optical properties of the water sample.
2. The Arduino reads its analog output through A0.
3. The metal-sensor module sends an analog signal to A1.
4. The DHT11 measures surrounding air temperature and humidity.
5. The Arduino processes the sensor readings every two seconds.
6. The OLED displays the readings.
7. The Serial Monitor also displays the sensor data.

## 6. Display Information

The OLED displays:
- Turbidity estimate (%)
- Turbidity raw value
- Metal sensor raw value
- Temperature (°C)
- Humidity (%)

## 7. Software Requirements

- Arduino IDE
- Adafruit GFX Library
- Adafruit SSD1306 Library
- DHT Sensor Library
- Adafruit Unified Sensor Library
- Wire Library

## 8. Applications

- Educational water-monitoring projects
- Basic turbidity experiments
- Environmental monitoring demonstrations
- Arduino sensor-interfacing projects
- Preliminary observation of sensor readings

## 9. Limitations

- Turbidity percentage is an approximate scaled value, not a calibrated NTU measurement.
- Metal sensor readings are raw analog values and do not directly indicate metal concentration.
- DHT11 measures surrounding air temperature and humidity, not water temperature.
- Sensor calibration is necessary for meaningful quantitative results.
- This prototype cannot certify that water is safe to drink.

## 10. Future Improvements

- Add a waterproof water-temperature sensor.
- Add SD card data logging.
- Add an RTC module for date and time.
- Add wireless monitoring.
- Add calibrated turbidity measurement.
- Add suitable calibrated metal-ion detection.

## 11. Conclusion

The Water Quality Tester demonstrates the use of Arduino Uno with multiple sensors and an OLED display. It provides basic sensor readings for educational and experimental purposes and can be improved with calibration, data logging, and additional sensors.