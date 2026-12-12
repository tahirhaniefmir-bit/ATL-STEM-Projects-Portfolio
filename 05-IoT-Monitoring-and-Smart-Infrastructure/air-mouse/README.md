# ATL-008: ESP32 MPU6050 Bluetooth Air Mouse

## Project Overview

The ESP32 MPU6050 Bluetooth Air Mouse is a motion-controlled wireless input device designed to control a computer cursor using hand movements.

The project uses an ESP32 development board and an MPU6050 accelerometer and gyroscope sensor. The MPU6050 detects changes in orientation and movement. The ESP32 processes the sensor data and can transmit mouse-control information to a paired computer using Bluetooth Low Energy (BLE) HID functionality.

The project demonstrates the use of motion sensing, wireless communication, microcontroller programming, and human-computer interaction.

## Project Information

| Detail | Description |
|---|---|
| Project ID | ATL-008 |
| Project Name | ESP32 MPU6050 Bluetooth Air Mouse |
| Category | Robotics and Control Systems |
| Project Type | Motion-Controlled Wireless Device |
| Microcontroller | ESP32 DevKit V1 |
| Motion Sensor | MPU6050 |
| Communication | Bluetooth Low Energy (BLE) |
| Sensor Interface | I2C |
| I2C Address | 0x68 |
| I2C SDA | GPIO 21 |
| I2C SCL | GPIO 22 |
| Control Buttons | GPIO 32 and GPIO 33 |

## Objectives

- Develop a wireless air mouse using ESP32.
- Detect hand movement using the MPU6050 sensor.
- Read accelerometer and gyroscope data.
- Process motion data using the ESP32.
- Demonstrate Bluetooth HID mouse communication.
- Understand I2C sensor interfacing.
- Explore motion-based human-computer interaction.

## Working Principle

1. The MPU6050 sensor detects changes in acceleration and angular velocity.
2. Sensor data is transferred to the ESP32 through the I2C communication interface.
3. The ESP32 reads and processes the sensor information.
4. Motion data can be converted into horizontal and vertical cursor movement.
5. The ESP32 communicates with a compatible computer using Bluetooth HID functionality.
6. The control buttons can be used for additional mouse functions, depending on the programmed firmware.

## Main Features

- Motion-based cursor control
- ESP32-based processing
- MPU6050 accelerometer and gyroscope
- Wireless Bluetooth communication
- I2C sensor interfacing
- Compact and portable design
- Additional control buttons

## Hardware Components

- ESP32 DevKit V1
- MPU6050 motion sensor
- Push buttons
- Jumper wires
- USB cable
- Suitable power supply

## Pin Connections

| Component | ESP32 Pin |
|---|---|
| MPU6050 VCC | 3.3V, subject to breakout-board specifications |
| MPU6050 GND | GND |
| MPU6050 SDA | GPIO 21 |
| MPU6050 SCL | GPIO 22 |
| Control Button 1 | GPIO 32 |
| Control Button 2 | GPIO 33 |

The buttons can be connected between their respective GPIO pins and GND when using the ESP32 internal pull-up configuration.

## Software Requirements

- Arduino IDE
- ESP32 board package
- Wire library
- Suitable MPU6050 library or register-level I2C code
- BLE HID mouse library compatible with the selected ESP32 board and Arduino core

## Sensor Diagnostic Program

The repository includes an MPU6050 register-analysis sketch to verify I2C communication and read important sensor registers.

This diagnostic program checks the sensor's identity, power-management settings, configuration registers, and interrupt status.

**Note:** The register-analysis sketch is a sensor testing program. It does not independently implement cursor movement or Bluetooth HID mouse control.

## Applications

- Wireless computer control
- Presentation control
- Motion-based human-computer interaction
- Assistive input-device demonstrations
- Robotics and embedded systems education
- ATL STEM exhibitions

## Advantages

- Wireless operation
- Natural hand-motion-based control
- Compact and portable hardware
- Demonstrates sensor fusion concepts
- Combines motion sensing and Bluetooth technology
- Provides practical experience with ESP32 programming

## Limitations

- Cursor accuracy depends on sensor calibration and motion processing.
- Sensor noise and hand movement can affect cursor stability.
- The MPU6050 requires suitable filtering and calibration for reliable motion tracking.
- Bluetooth HID compatibility depends on the ESP32 board, firmware, and host computer.
- The diagnostic sketch alone does not provide complete mouse functionality.

## Future Improvements

- Add cursor sensitivity adjustment.
- Implement motion filtering and calibration.
- Add an emergency stop or motion-lock function.
- Add left-click and right-click controls.
- Add a rechargeable battery and compact enclosure.
- Improve cursor stability using sensor fusion.
- Add a mode for switching between different computers.

## Conclusion

The ESP32 MPU6050 Bluetooth Air Mouse demonstrates how motion sensors and wireless communication can be combined to create an alternative computer input device.

The project provides practical learning in I2C communication, accelerometer and gyroscope interfacing, embedded programming, Bluetooth technology, and human-computer interaction.

**Developed for:** Atal Tinkering Lab (ATL) – STEM Learning and Innovation

**Project ID:** ATL-008