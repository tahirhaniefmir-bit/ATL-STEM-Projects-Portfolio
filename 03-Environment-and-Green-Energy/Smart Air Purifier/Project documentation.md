Project Documentation

Arduino-Powered Smart Air Purifier

Project ID: ATL-ENV-002

Category: Environment and Green Energy

1. Introduction

Air pollution and poor indoor air quality are important environmental concerns. Dust, smoke, and other airborne pollutants can affect the quality of air in homes, classrooms, and workplaces.

The Arduino-Powered Smart Air Purifier is an educational prototype designed to demonstrate how sensors and automation can be combined with an air-filtration system.

The project uses an MQ-135 sensor to monitor changes in surrounding air. An Arduino UNO processes the sensor readings and controls a DC fan through a relay module. A HEPA filter is installed in the airflow path to capture airborne particles.

2. Problem Statement

People may not always notice changes in indoor air quality. Manually operating an air purifier also requires continuous human attention.

This project demonstrates an automatic system that monitors sensor readings and activates a fan-based filtration arrangement when the readings cross a predefined threshold.

3. Aim

To design and develop an Arduino-based smart air purifier that monitors changes in air quality and automatically controls a DC fan to circulate air through a HEPA filter.

4. Objectives

- Detect changes in surrounding air quality.
- Read sensor values using Arduino UNO.
- Automate the operation of a DC fan.
- Use a relay module for fan switching.
- Filter airborne particles using a HEPA filter.
- Indicate purifier operation through an LED.
- Understand the application of sensors in environmental automation.

5. Components Used

1. Arduino UNO
2. MQ-135 Air Quality Sensor
3. DC Fan
4. Relay Module
5. HEPA Filter
6. LED
7. 220Ω Resistor
8. Connecting wires
9. External DC power supply for the fan
10. Prototype enclosure or mounting base

6. Block Diagram

Air Monitoring → MQ-135 Sensor → Arduino UNO → Relay Module → DC Fan → HEPA Filter

The LED is connected to the Arduino as a visual status indicator.

7. Working Principle

Step 1: Air Monitoring

The MQ-135 sensor monitors changes in the surrounding air and provides an analog output signal.

Step 2: Signal Processing

The Arduino UNO reads the sensor output through its analog input pin.

Step 3: Threshold Comparison

The Arduino compares the sensor reading with a predefined threshold value stored in the program.

Step 4: Relay Activation

When the sensor reading exceeds the selected threshold, the Arduino activates the relay module.

Step 5: Fan Operation

The relay switches ON the DC fan using an appropriate external power supply.

Step 6: Air Filtration

The fan draws air through the HEPA filter. The filter captures airborne particles as air passes through its filtering material.

Step 7: LED Indication

The LED provides a visual indication of the purifier's operating status.

Step 8: Automatic Control

When the sensor reading falls below the programmed threshold, the Arduino can switch OFF the fan according to the programmed logic.

8. Suggested Pin Connections

Component| Arduino UNO Connection
MQ-135 VCC| 5V, if supported by the module
MQ-135 GND| GND
MQ-135 AO| A0
Relay IN| D7
Relay VCC| Module-rated supply
Relay GND| GND
LED Anode (+)| D6 through 220Ω resistor
LED Cathode (-)| GND

DC Fan Power Connection

- External DC supply positive → Relay COM
- Relay NO → Fan positive
- Fan negative → External DC supply negative

The relay contacts must be rated for the fan's voltage and starting current. The Arduino should control the relay input, not power the fan directly.

9. Software Requirements

- Arduino IDE
- Arduino UNO board package
- USB cable for programming
- Arduino programming language (C/C++)

The program reads the MQ-135 analog output and compares it with a configurable threshold. It controls the relay and LED according to the comparison.

10. Expected Output

Sensor Condition| Fan Status| LED Status
Reading below threshold| OFF| OFF
Reading above threshold| ON| ON

The threshold must be selected after observing and calibrating the sensor in the intended environment.

11. Applications

- Indoor air-quality demonstrations
- School science exhibitions
- ATL STEM projects
- Environmental monitoring models
- Sensor-based automation learning
- Demonstration of air-filtration principles

12. Advantages

- Automatic operation
- Simple Arduino-based control
- Demonstrates real-world sensor applications
- Uses a replaceable filtration element
- Helps students understand environmental technology

13. Limitations

- MQ-135 does not provide certified AQI measurements.
- Sensor readings require calibration.
- The sensor responds to multiple gases and environmental conditions.
- A HEPA filter does not remove all gaseous pollutants.
- Filtration performance depends on filter quality, airflow, sealing, and fan capacity.
- The prototype does not identify individual pollutants.

14. Safety Precautions

- Use a suitable low-voltage DC fan.
- Never connect the fan directly to an Arduino digital pin.
- Use a relay rated for the fan's voltage and current.
- Check the relay module's operating voltage and trigger logic.
- Use a 220Ω resistor in series with the LED.
- Keep electronic components away from moisture.
- Ensure that the HEPA filter is correctly fitted.
- Do not obstruct the fan's airflow.
- Disconnect power before changing connections.

15. Future Improvements

- Add an OLED display to show sensor readings.
- Add a PM2.5 sensor for particulate measurement.
- Add a temperature and humidity sensor.
- Add fan-speed control using a suitable motor driver.
- Add Wi-Fi monitoring using ESP32.
- Develop a filter replacement reminder.
- Use a calibrated air-quality measurement system.

16. Conclusion

The Arduino-Powered Smart Air Purifier demonstrates how environmental sensors, microcontrollers, relays, fans, and filtration systems can work together.

The project provides students with practical knowledge of electronics, programming, environmental monitoring, and automation. It is a useful STEM learning model for understanding the basic principles of smart air purification.