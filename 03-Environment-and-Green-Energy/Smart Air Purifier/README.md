ATL-ENV-002: Arduino-Powered Smart Air Purifier

Project Overview

The Arduino-Powered Smart Air Purifier is an environmental monitoring and air-filtration project developed using Arduino UNO, MQ-135 air-quality sensor, DC fan, relay module, HEPA filter, LED, and a 220Ω resistor.

The system monitors changes in surrounding air using the MQ-135 sensor. When the sensor reading crosses a predefined threshold, the Arduino activates the relay, which switches ON the DC fan. The fan pulls air through the HEPA filter to capture airborne particles.

An LED indicator displays the operating status of the purifier.

Project Information

Detail| Description
Project ID| ATL-ENV-002
Project Name| Arduino-Powered Smart Air Purifier
Category| Environment and Green Energy
Project Type| Environmental Monitoring and Automation
Microcontroller| Arduino UNO
Air Quality Sensor| MQ-135
Output Device| DC Fan
Switching Device| Relay Module
Filtration System| HEPA Filter
Indicator| LED
Resistor| 220Ω

Objectives

- Monitor changes in surrounding air quality.
- Detect changes using the MQ-135 sensor.
- Automatically control a DC fan based on sensor readings.
- Filter airborne particles using a HEPA filter.
- Indicate the purifier's operating status using an LED.
- Demonstrate sensor-based environmental automation.

Working Principle

1. The MQ-135 sensor monitors changes in the surrounding air.
2. The sensor sends an analog signal to the Arduino UNO.
3. Arduino compares the sensor reading with a predefined threshold.
4. If the reading exceeds the threshold, the relay activates.
5. The relay switches ON the DC fan.
6. The fan draws air through the HEPA filter.
7. The filter captures airborne particles as air passes through it.
8. The LED indicates the operating status of the purifier.
9. When the sensor reading falls below the programmed threshold, the Arduino can switch OFF the fan.

Main Features

- Automatic fan operation
- Continuous air-quality monitoring
- HEPA-based particle filtration
- LED status indication
- Arduino-based automation
- Adjustable sensor threshold

Applications

- School science exhibitions
- ATL STEM projects
- Indoor air-quality demonstrations
- Environmental monitoring models
- Educational automation projects

Technologies Used

- Arduino UNO
- MQ-135 Sensor
- Relay Switching
- DC Fan Control
- HEPA Filtration
- Embedded C/C++ Programming

Repository Structure

ATL-ENV-002-Arduino-Powered-Smart-Air-Purifier/
│
├── README.md
├── code/
│   └── smart-air-purifier.ino
├── circuit-diagram/
│   └── smart-air-purifier-circuit.png
├── components/
│   └── components.md
├── images/
├── documentation/
│   └── project-documentation.md
└── videos/
    └── video-details.md

Limitations

- MQ-135 readings require calibration.
- The sensor does not directly provide certified AQI values.
- HEPA filters capture particles but do not remove every gaseous pollutant.
- Filtration performance depends on filter quality, airflow, and proper sealing.

Safety Precautions

- Use a suitable external DC power supply for the fan.
- Never connect the fan directly to an Arduino digital pin.
- Use a relay rated for the fan's voltage and current.
- Keep electronic components away from moisture.
- Ensure proper airflow through the HEPA filter.

Future Improvements

- Add an OLED display for sensor readings.
- Add a PM2.5 sensor for particulate monitoring.
- Add temperature and humidity monitoring.
- Add Wi-Fi-based monitoring using ESP32.
- Add a filter replacement reminder.
- Introduce multiple fan-speed control.

Conclusion

The Arduino-Powered Smart Air Purifier demonstrates how sensors, microcontrollers, relays, fans, and filtration systems can work together to create an automated environmental monitoring and air-filtration model.

This project provides practical learning in electronics, programming, environmental technology, and automation.

Developed for: Atal Tinkering Lab (ATL) – STEM Learning and Innovation

Project ID: ATL-ENV-002