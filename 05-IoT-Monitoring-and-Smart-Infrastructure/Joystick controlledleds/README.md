# Joystick-Controlled LEDs Using Arduino Nano

## Project Overview

The Joystick-Controlled LEDs project is an interactive electronics project that uses an Arduino Nano, a joystick module, and five LEDs to demonstrate directional control.

The joystick provides two analog signals corresponding to horizontal (X-axis) and vertical (Y-axis) movement. Arduino Nano reads these values and determines the joystick's direction.

Based on the joystick position, the corresponding LED turns ON:

- Up LED
- Right LED
- Left LED
- Middle LED
- Down LED

When the joystick is in its calibrated centre position, the middle LED turns ON. When it is moved in a particular direction, the corresponding directional LED turns ON.

## Project Information

| Detail | Description |
|---|---|
| Project Name | Joystick-Controlled LEDs |
| Project Category | Arduino and Electronics |
| Project Type | Interactive Input and Output System |
| Microcontroller | Arduino Nano |
| Input Device | Joystick Module |
| Output Devices | Five LEDs |
| X-Axis Input | A0 |
| Y-Axis Input | A1 |
| Programming Language | Arduino C/C++ |

## Objectives

- Interface a joystick module with Arduino Nano.
- Read analog values from the X and Y axes.
- Detect five joystick positions.
- Control five LEDs according to joystick movement.
- Understand analog input and digital output.
- Learn conditional programming and dead-zone calibration.

## Working Principle

1. The joystick module generates analog signals through its X and Y output pins.
2. Arduino Nano reads these signals through A0 and A1.
3. The program compares the readings with calibrated centre values.
4. A dead zone is used to identify the centre position and avoid unwanted directional switching.
5. The corresponding LED turns ON according to the detected direction.
6. The Serial Monitor displays the X, Y, DX, and DY values.

## LED Indications

| Joystick Position | LED Activated | Arduino Pin |
|---|---|---|
| Up | Up LED | D2 |
| Right | Right LED | D3 |
| Left | Left LED | D4 |
| Centre | Middle LED | D5 |
| Down | Down LED | D6 |

## Hardware Components

- Arduino Nano – 1
- Joystick Module – 1
- LEDs – 5
- 220Ω Resistors – 5
- Breadboard – 1
- Jumper Wires – As required
- USB Cable – 1

## Pin Connections

### Joystick Module

| Joystick Pin | Arduino Nano |
|---|---|
| VCC | 5V, if supported by the module |
| GND | GND |
| VRx | A0 |
| VRy | A1 |
| SW | Not used in the supplied program |

### LED Connections

| LED | Arduino Nano Pin |
|---|---|
| Up LED | D2 |
| Right LED | D3 |
| Left LED | D4 |
| Middle LED | D5 |
| Down LED | D6 |

Connect each LED anode through its own 220Ω resistor to the assigned digital pin. Connect each LED cathode to GND.

## Software Requirements

- Arduino IDE
- Arduino Nano board support
- Arduino C/C++ programming language
- Serial Monitor for observing joystick readings

## Applications

- Directional control systems
- Robotics projects
- Joystick-based navigation
- Interactive STEM learning models
- Basic gaming controllers
- Embedded systems demonstrations

## Advantages

- Simple and low-cost design.
- Easy joystick interfacing.
- Five directional LED indications.
- Demonstrates analog-to-digital conversion.
- Helps understand X-axis and Y-axis movement.
- Dead-zone logic reduces unwanted switching near the centre.

## Limitations

- The system provides only five directional indications.
- Diagonal movement is assigned to the dominant axis.
- The centre calibration values may need adjustment for another joystick.
- The system does not control motors or other external devices.

## Future Improvements

- Add an OLED display to show joystick direction.
- Add a buzzer for directional audio feedback.
- Control a robot using the joystick.
- Add diagonal direction detection.
- Add joystick-controlled servo motors.
- Develop a wireless joystick control system.

## Conclusion

The Joystick-Controlled LEDs project demonstrates how an analog joystick can be interfaced with Arduino Nano to control multiple digital outputs.

It provides practical learning in analog sensor reading, directional detection, calibration, conditional statements, and electronic output control.

**Developed for:** Atal Tinkering Lab (ATL) – STEM Learning and Innovation