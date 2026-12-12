# ATL-009: Flood Detection System

## Project Overview

The Flood Detection System is an Arduino-based project designed to monitor water levels and provide visual and audio alerts when the water level rises.

The system uses an Arduino UNO connected to an analog water-level sensor. Four LEDs — green, yellow, blue, and red — indicate different water-level stages. A buzzer is activated when the sensor reading reaches the peak-water-level threshold.

The Arduino continuously reads the sensor value and compares it with predefined thresholds. The corresponding LEDs are activated to indicate the detected water level.

## Project Information

| Detail | Description |
|---|---|
| Project ID | ATL-009 |
| Project Name | Flood Detection System |
| Category | Smart Home and Automation |
| Project Type | Water-Level Monitoring and Alert System |
| Microcontroller | Arduino UNO |
| Sensor | Analog Water-Level Sensor |
| Sensor Input | A0 |
| Green LED | D3 |
| Yellow LED | D4 |
| Blue LED | D5 |
| Red LED | D6 |
| Buzzer | D7 |
| Programming Language | Arduino C/C++ |

## Objectives

- Monitor water levels using an analog water sensor.
- Detect different water-level stages.
- Display water-level conditions using four LEDs.
- Activate a buzzer at the peak-water-level condition.
- Display sensor readings through the Serial Monitor.
- Demonstrate an Arduino-based flood warning system.

## Working Principle

1. The water-level sensor detects the presence and level of water.
2. It sends an analog signal to Arduino UNO through pin A0.
3. Arduino reads the sensor value using `analogRead()`.
4. The program compares the reading with predefined thresholds.
5. Green, yellow, blue, and red LEDs indicate the different water-level stages.
6. When the reading reaches 650 or above, all four LEDs turn ON and the buzzer is activated.
7. The sensor reading and water-level status are displayed in the Serial Monitor.

## Water-Level Indications

| Sensor Reading | Water-Level Condition | LED Indication | Buzzer |
|---|---|---|---|
| Below 200 | Low | Green ON | OFF |
| 200 to below 400 | Medium | Green + Yellow ON | OFF |
| 400 to below 650 | High | Green + Yellow + Blue ON | OFF |
| 650 and above | Peak | All four LEDs ON | ON |

**Note:** These are the programmed sensor thresholds. Actual readings depend on the sensor, water conditions, and installation.

## Main Features

- Continuous water-level monitoring
- Four-stage water-level indication
- Four LED warning indicators
- Automatic buzzer activation at peak level
- Analog sensor reading
- Serial Monitor status display
- Adjustable detection thresholds

## Hardware Components

- Arduino UNO
- Analog Water-Level Sensor
- Green LED
- Yellow LED
- Blue LED
- Red LED
- 220Ω resistors for LEDs
- Buzzer
- Jumper wires
- Breadboard
- USB cable or suitable power supply

## Pin Connections

| Component | Arduino UNO Pin |
|---|---|
| Water Sensor Signal | A0 |
| Water Sensor VCC | 5V, if supported |
| Water Sensor GND | GND |
| Green LED | D3 through resistor |
| Yellow LED | D4 through resistor |
| Blue LED | D5 through resistor |
| Red LED | D6 through resistor |
| Buzzer Positive (+) | D7 |
| Buzzer Negative (-) | GND |

## Applications

- Flood monitoring demonstrations
- Water-level warning systems
- School and college STEM projects
- Water tank level monitoring
- Basement water monitoring
- Environmental monitoring prototypes

## Advantages

- Simple and affordable design.
- Provides four different water-level indications.
- Gives an audible warning at peak level.
- Continuously monitors sensor readings.
- Easy to build and understand.
- Threshold values can be adjusted in the program.

## Limitations

- The basic system monitors water near the sensor location.
- Sensor readings may vary depending on water conditions.
- The system does not automatically stop water flow.
- It does not send remote notifications.
- The threshold values require calibration for the actual sensor and installation.

## Future Improvements

- Add an OLED or LCD display to show water-level readings.
- Add GSM or Wi-Fi notifications for remote flood alerts.
- Add multiple water sensors for different locations.
- Add a water pump or valve control mechanism.
- Store water-level readings with date and time.
- Develop a mobile monitoring application.

## Safety Precautions

- Keep the Arduino and other electronic components away from water.
- Expose only the sensing part of the sensor to water.
- Check the sensor's operating voltage before connecting it.
- Use a separate 220Ω resistor in series with each LED.
- Use a transistor driver if the buzzer requires more current than an Arduino pin can safely provide.
- Disconnect power before changing circuit connections.

## Conclusion

The Flood Detection System demonstrates how Arduino UNO and an analog water-level sensor can be used to monitor rising water levels and provide visual and audio warnings.

The project introduces students to analog sensor interfacing, threshold-based decision-making, LED indicators, and basic flood warning technology.

**Developed for:** Atal Tinkering Lab (ATL) – STEM Learning and Innovation

**Project ID:** ATL-009