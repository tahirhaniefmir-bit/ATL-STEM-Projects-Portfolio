# PROJECT DOCUMENTATION
## ATL-ENV-001: Automated Hydroponics System

### Abstract
This project demonstrates a small hydroponic growing setup controlled by Arduino UNO. An analogue pH sensor monitors the nutrient solution, while a relay switches a DC water pump on a timed circulation schedule. The pH reading is reported to the Serial Monitor so the operator can decide whether manual adjustment is needed.

### Introduction
Hydroponics is a method of growing plants without soil by supplying roots with water containing dissolved nutrients. This model introduces electronic monitoring and automated water circulation in a school STEM setting.

### Aim
To build an Arduino UNO-based hydroponic model that monitors pH and controls a water pump through a relay.

### Objectives
1. Measure solution pH using an analogue pH sensor.
2. Read the sensor output using Arduino UNO.
3. Report pH readings and range status through the Serial Monitor.
4. Operate a DC water pump using a relay.
5. Circulate nutrient solution through tubing and the growing container.
6. Demonstrate sensor interfacing, relay control and sustainable agriculture.

### Components and Functions
- Arduino UNO: reads sensor data and controls the relay.
- pH sensor and probe: measures acidity/alkalinity.
- Relay module: switches the pump supply.
- DC water pump: moves solution through tubing.
- Hydroponic container/reservoir: holds nutrient solution.
- Tubing: carries solution between reservoir and growing area.
- Net pots/plants: demonstrate soil-free cultivation.
- External pump supply: powers the pump at its rated voltage/current.

### System Operation
The pH probe is placed in the nutrient solution according to its manufacturer's instructions. The sensor analogue output connects to A0. Arduino samples the signal and calculates an estimated pH using calibration constants determined from buffer solutions. The reading and a low/within-range/high message are sent to the Serial Monitor.

Separately, Arduino runs a timed pump cycle. The relay switches the pump on for the configured ON duration and off for the configured OFF duration. The solution circulates through the tubing and growing area. If pH is outside the configured range, the operator checks and adjusts the solution manually. The pump does not correct pH.

### Circuit Design
- pH module AO → Arduino A0
- pH module GND → Arduino GND
- pH module VCC → rated supply (5V only if supported)
- Relay IN → Arduino D7
- Relay VCC/GND → as specified by relay module
- External pump supply positive → relay COM
- Relay NO → pump positive
- Pump negative → external supply negative

Use a low-voltage DC pump and correctly rated supply. Keep electrical parts protected from water. Refer to `circuit-diagram/automated-hydroponics-circuit.png`.

### Software Description
The program initialises serial communication and the relay, samples the pH sensor, averages ADC readings, converts the average to voltage, calculates pH using calibration slope and offset, reports status and operates the pump on a timed schedule. Calibration constants are sensor-specific placeholders until calibrated.

### Testing Procedure
1. Verify pH sensor output and calibrate it using buffer solutions.
2. Test relay switching without the pump connected.
3. Connect the pump supply and confirm timed operation.
4. Check water flow through tubing and inspect for leaks.
5. Compare pH readings with suitable reference buffers or a calibrated meter.
Record actual measurements and observations; do not claim accuracy or plant-growth results without testing.

### Safety Precautions
- Use a low-voltage DC pump and compatible external supply.
- Keep electronics and connectors away from water.
- Do not touch electrical connections with wet hands.
- Do not let the pump run dry.
- Calibrate and store the pH probe according to manufacturer instructions.
- The pump circulates solution; it does not dose chemicals or correct pH.

### Limitations
The basic model does not measure water level, nutrient concentration, electrical conductivity (EC), temperature or dissolved oxygen. It does not automatically dose pH-up/pH-down chemicals or nutrients.

### Future Scope
An OLED display, water-level sensor, temperature sensor, EC sensor, Wi-Fi monitoring and a separately engineered dosing subsystem may be added in future versions.

### Conclusion
The Automated Hydroponics System combines plant science, electronics and programming. It provides a practical demonstration of pH monitoring and timed water circulation and introduces students to smart agriculture and sustainable growing.
