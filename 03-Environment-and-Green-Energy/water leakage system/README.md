# ATL-007: Water Leakage Detection System

## Project Overview

The Water Leakage Detection System is an Arduino-based project designed to detect the presence of water and provide an immediate warning through an LED and buzzer.

The system uses an Arduino UNO connected to a water sensor. The sensor continuously monitors the presence of water and sends an analog signal to the Arduino. When the sensor reading exceeds a predefined threshold, the Arduino activates a red LED and buzzer to indicate possible water leakage.

When the water level or sensor reading falls below the threshold, the LED and buzzer are switched OFF.

This project demonstrates a simple and affordable approach to water leakage detection and alert systems.

## Project Information

| Detail | Description |
|---|---|
| Project ID | ATL-007 |
| Project Name | Water Leakage Detection System |
| Category | Smart Home and Automation |
| Project Type | Water Detection and Alert System |
| Microcontroller | Arduino UNO |
| Sensor | Water Sensor |
| Sensor Input | Analog Pin A1 |
| Red LED | Digital Pin D2 |
| Buzzer | Digital Pin D3 |
| Programming Language | Arduino C/C++ |

## Objectives

- Detect the presence of water using a water sensor.
- Monitor sensor readings continuously.
- Activate a red LED when water is detected.
- Generate an audible warning using a buzzer.
- Understand analog sensor interfacing with Arduino.
- Demonstrate a basic water leakage alert system.

## Working Principle

1. The water sensor monitors the presence of water.
2. It sends an analog signal to Arduino UNO through pin A1.
3. Arduino reads the sensor value using `analogRead()`.
4. The program compares the sensor reading with a predefined threshold of 300.
5. If the reading is greater than 300, water detection is indicated.
6. The red LED and buzzer turn ON.
7. If the reading is 300 or below, the red LED and buzzer remain OFF.

## Main Features

- Continuous water sensing
- Analog sensor monitoring
- Automatic leakage alert
- Red LED warning indication
- Audible buzzer alert
- Adjustable detection threshold
- Serial Monitor readings for testing

## Pin Connections

| Component | Arduino UNO Pin |
|---|---|
| Water Sensor Signal | A1 |
| Water Sensor VCC | 5V, if supported by the sensor |
| Water Sensor GND | GND |
| Red LED | D2 through a 220Ω resistor |
| Buzzer Positive (+) | D3 |
| Buzzer Negative (-) | GND |

## Applications

- Home water leakage detection
- Kitchen and bathroom water monitoring
- Water tank overflow warning demonstrations
- Basement water detection
- Laboratory water leakage alerts
- School STEM exhibitions

## Technologies Used

- Arduino UNO
- Analog Water Sensor
- Analog-to-Digital Conversion
- Arduino C/C++ Programming
- Electronic Alert System

## Repository Structure

```text
ATL-007-Water-Leakage-Detection-System/
│
├── README.md
├── code/
│   └── water-leakage-detection.ino
├── circuit-diagram/
├── components/
│   └── components.md
├── images/
├── documentation/
│   └── project-documentation.md
└── videos/
```

## Advantages

- Simple and affordable design.
- Provides immediate visual and audio alerts.
- Easy to build and understand.
- Continuously monitors sensor readings.
- Useful for learning analog sensor interfacing.

## Limitations

- Detection depends on the sensor's placement and sensitivity.
- The threshold may need adjustment for different environments.
- The basic prototype does not identify the exact source of leakage.
- It does not automatically shut off the water supply.
- The sensor may be affected by moisture, dirt, or corrosion.

## Future Improvements

- Add an OLED display to show sensor readings.
- Add a relay-controlled water supply valve.
- Add Bluetooth or Wi-Fi notifications.
- Add multiple water sensors for different locations.
- Store leakage alerts with date and time.
- Develop a mobile monitoring application.

## Safety Precautions

- Keep the Arduino and other electronic components away from water.
- Expose only the sensing part of the water sensor to the area being monitored.
- Check the sensor's operating voltage before connecting it.
- Use a suitable resistor with the LED.
- Use a transistor driver if the buzzer requires more current than an Arduino pin can safely provide.

## Conclusion

The Water Leakage Detection System demonstrates how an Arduino UNO and an analog water sensor can be used to detect water and generate an alert through an LED and buzzer.

The project introduces students to sensor interfacing, analog input processing, conditional programming, and basic home automation.

**Developed for:** Atal Tinkering Lab (ATL) – STEM Learning and Innovation

**Project ID:** ATL-007