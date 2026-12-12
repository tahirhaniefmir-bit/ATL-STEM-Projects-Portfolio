Components List

Arduino-Powered Smart Air Purifier

Project ID: ATL-ENV-002

Category: Environment and Green Energy

1. Hardware Components

S. No.| Component Name| Quantity| Purpose
1| Arduino UNO| 1| Main microcontroller
2| MQ-135 Air Quality Sensor Module| 1| Detects changes in surrounding air
3| DC Fan| 1| Moves air through the filter
4| Relay Module| 1| Controls DC fan switching
5| HEPA Filter| 1| Captures airborne particles
6| LED| 1| Indicates purifier operating status
7| 220Ω Resistor| 1| Limits current through LED
8| Jumper Wires| As required| Electrical connections
9| USB Cable| 1| Arduino programming and power
10| External DC Power Supply| 1| Supplies power to the DC fan
11| Prototype Enclosure| 1| Holds the purifier assembly

2. Main Component Functions

Arduino UNO

Acts as the main controller. It reads the MQ-135 sensor output and controls the relay and LED.

MQ-135 Sensor

Detects changes in the surrounding air by responding to various gases and air contaminants.

DC Fan

Moves air through the filtration system.

Relay Module

Acts as an electrically controlled switch to turn the DC fan ON or OFF.

HEPA Filter

Captures airborne particles as air passes through the filter material.

LED

Provides visual indication of the purifier's operating status.

220Ω Resistor

Limits the current flowing through the LED to protect it.

3. Suggested Pin Connections

MQ-135 Sensor

- VCC → Arduino 5V, if supported by the sensor module
- GND → Arduino GND
- AO → Arduino A0

Relay Module

- IN → Arduino D7
- VCC → Module-rated supply
- GND → Arduino GND

LED

- Anode (+) → Arduino D6 through 220Ω resistor
- Cathode (-) → Arduino GND

DC Fan

- External supply positive → Relay COM
- Relay NO → Fan positive
- Fan negative → External supply negative

4. Software Requirements

- Arduino IDE
- Arduino UNO board package
- Arduino C/C++ programming language

5. Additional Requirements

- Suitable mounting base
- Air-tight filter holder or enclosure
- Ventilation openings
- Insulated electrical connections

6. Important Notes

1. Use an external power supply suitable for the DC fan.
2. Never power the fan directly from an Arduino digital pin.
3. Check the relay's voltage and current ratings before connecting the fan.
4. Calibrate the MQ-135 sensor before selecting the operating threshold.
5. Fit the HEPA filter securely so air passes through the filter instead of bypassing it.
6. Confirm the operating voltage of the MQ-135 module and relay module before wiring.
7. This project is an educational prototype and not a certified air-quality measuring or air-purification device.