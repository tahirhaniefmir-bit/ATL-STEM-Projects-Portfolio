AIR POLLUTION MONITORING SYSTEM USING ARDUINO

1. Project Title

Air Pollution Monitoring System Using Arduino, MQ-135 Gas Sensor and Dust Sensor

2. Abstract

The Air Pollution Monitoring System is designed to monitor air quality using an Arduino Uno, MQ-135 gas sensor, and dust sensor. The system measures changes in gas concentration and airborne dust levels and displays the sensor readings on a 16×2 I2C LCD.

An LED is used as an indicator to alert users when either sensor reading exceeds its predefined threshold. The sensor readings are also displayed on the Arduino Serial Monitor for observation and analysis.

This project provides a simple and low-cost method of demonstrating air pollution monitoring using electronic sensors and a microcontroller.

3. Introduction

Air pollution is one of the major environmental problems affecting human health and the environment. Monitoring air quality is important for understanding pollution levels and identifying changes in environmental conditions.

This project uses an Arduino-based monitoring system to detect changes in air quality. The MQ-135 sensor is used to detect certain gases, while the dust sensor measures a signal related to airborne particles.

The Arduino processes the sensor readings and displays them on an LCD. When the readings exceed predefined thresholds, an LED turns ON to indicate a pollution alert.

4. Objectives

- To monitor air quality using an MQ-135 gas sensor.
- To detect airborne dust using a dust sensor.
- To display sensor readings on a 16×2 LCD.
- To provide a visual pollution alert using an LED.
- To monitor sensor values through the Serial Monitor.
- To develop a low-cost environmental monitoring prototype.

5. Components Required

No.| Component Name| Quantity
1| Arduino Uno| 1
2| MQ-135 Gas Sensor Module| 1
3| Dust Sensor Module (Analog Output)| 1
4| 16×2 LCD Display with I2C Module| 1
5| LED| 1
6| 220Ω or 330Ω Resistor| 1
7| Breadboard| 1
8| Jumper Wires| As required
9| USB Cable| 1
10| DC Power Supply| 1

6. Hardware Connections

6.1 MQ-135 Sensor Connections

MQ-135 Pin| Arduino Pin
VCC| Appropriate supply
GND| GND
AO| A0

6.2 Dust Sensor Connections

Dust Sensor Pin| Arduino Pin
VCC| As specified by sensor
GND| GND
Analog Output| A1

6.3 LCD I2C Connections

LCD Pin| Arduino Pin
VCC| Appropriate supply
GND| GND
SDA| A4
SCL| A5

The LCD I2C address used in the program is "0x27".

6.4 LED Connections

LED Connection| Arduino Pin
Anode (+) through resistor| D8
Cathode (-)| GND

7. Working Principle

The system works by continuously monitoring the analog outputs of the MQ-135 gas sensor and dust sensor.

1. The MQ-135 sensor detects changes in certain gases present in the surrounding air.
2. The dust sensor produces an analog signal related to airborne particles.
3. The Arduino reads the MQ-135 value through analog pin A0.
4. The Arduino reads the dust sensor value through analog pin A1.
5. Both readings are displayed on the 16×2 LCD.
6. The readings are also transmitted to the Serial Monitor.
7. The Arduino compares the sensor readings with predefined threshold values.
8. If either sensor reading exceeds its threshold, the LED turns ON.
9. Otherwise, the LED remains OFF.

8. Threshold Values

The project uses the following initial threshold values:

Sensor| Arduino Pin| Threshold
MQ-135| A0| 400
Dust Sensor| A1| 300

The LED turns ON when:

"MQ135 > 400 OR Dust > 300"

These are raw analog thresholds and should be adjusted according to sensor testing and calibration.

9. Software Requirements

- Arduino IDE
- Arduino Uno Board
- Wire Library
- LiquidCrystal_I2C Library
- Arduino Programming Language (C/C++)

10. Program Description

The Arduino program performs the following operations:

- Initializes the LCD and sensor pins.
- Reads analog values from both sensors.
- Prints the readings to the Serial Monitor.
- Displays the sensor values on the LCD.
- Compares the readings with predefined thresholds.
- Controls the LED according to the pollution alert condition.
- Repeats the monitoring process every second.

11. Applications

- Indoor air-quality monitoring prototypes.
- Environmental monitoring projects.
- Educational electronics experiments.
- Air pollution awareness systems.
- Basic industrial environmental monitoring demonstrations.
- Smart environmental monitoring systems.

12. Advantages

- Low-cost monitoring system.
- Simple circuit design.
- Real-time sensor reading display.
- Easy-to-understand operation.
- Visual pollution indication using an LED.
- Arduino-based programmable system.

13. Limitations

- Sensor readings require calibration.
- The MQ-135 cannot accurately identify every individual gas.
- Dust sensor readings depend on the selected sensor model.
- Temperature and humidity can affect sensor readings.
- The system does not provide certified air-quality measurements.
- The LED indicates a threshold alert but does not identify which sensor triggered it.

14. Future Scope

- Add a buzzer for an audible pollution alert.
- Add Wi-Fi or Bluetooth monitoring.
- Display pollution status such as NORMAL or ALERT.
- Store sensor readings using an SD card.
- Add an IoT dashboard for remote monitoring.
- Use calibrated sensors to calculate meaningful gas and particulate concentrations.

15. Safety Precautions

- Check the operating voltage of all sensor modules.
- Do not exceed the Arduino analog input voltage limits.
- Use a current-limiting resistor with the LED.
- Allow the MQ-135 sensor to warm up according to its datasheet.
- Ensure proper electrical connections.
- Do not use this prototype as a certified safety or air-quality instrument.

16. Conclusion

The Air Pollution Monitoring System using Arduino, MQ-135, and a dust sensor demonstrates a simple method of monitoring changes in air quality.

The system reads sensor values, displays them on an LCD, and provides a visual alert through an LED whenever the readings exceed predefined thresholds.

This project is useful for learning Arduino programming, sensor interfacing, analog signal processing, and environmental monitoring. It can be further improved by adding wireless communication, data logging, and calibrated air-quality measurements.