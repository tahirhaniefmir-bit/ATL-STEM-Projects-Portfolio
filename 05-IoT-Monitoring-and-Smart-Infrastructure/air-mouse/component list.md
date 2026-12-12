# COMPONENT LIST
# ESP32 MPU6050 Bluetooth Air Mouse

**Project ID:** ATL-008

**Category:** Robotics and Control Systems

## 1. Hardware Components

| S. No. | Component Name | Quantity | Purpose |
|---|---|---:|---|
| 1 | ESP32 DevKit V1 (30-pin) | 1 | Main microcontroller and Bluetooth communication |
| 2 | MPU6050 Module | 1 | Detects acceleration and angular movement |
| 3 | Push Buttons | 2 | Additional mouse controls |
| 4 | Jumper Wires | As required | Electrical connections |
| 5 | USB Cable | 1 | Programming and power supply |
| 6 | Suitable Power Supply | 1 | Powers the ESP32 and sensor |
| 7 | Enclosure or Mounting Frame | 1, optional | Holds the electronics securely |

## 2. Main Component Functions

### ESP32 DevKit V1
Acts as the main controller. It communicates with the MPU6050, processes motion information, and supports Bluetooth communication.

### MPU6050
A six-axis motion sensor containing a three-axis accelerometer and a three-axis gyroscope. It measures acceleration and angular velocity along three axes.

### Push Buttons
Provide additional user controls. Their functions depend on the firmware and may include mouse clicks, motion enable/disable, or mode selection.

### Jumper Wires
Connect the MPU6050 and push buttons to the ESP32.

### USB Cable
Used for uploading programs and powering the ESP32 during development.

## 3. Pin Connections

### MPU6050 Connections

| MPU6050 Pin | ESP32 Pin |
|---|---|
| VCC | 3.3V, subject to breakout specifications |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |
| AD0 | GND for I2C address 0x68, if required |

### Push Button Connections

| Button | ESP32 Pin |
|---|---|
| Button 1 | GPIO 32 |
| Button 2 | GPIO 33 |

For active-LOW buttons, connect the other terminal of each button to GND and configure the GPIO as `INPUT_PULLUP`.

## 4. Software Requirements

- Arduino IDE
- ESP32 Board Package
- Wire Library
- MPU6050 Library, if using library-based sensor code
- Compatible BLE HID Mouse Library
- Arduino C/C++ Programming Language

## 5. Communication Details

| Parameter | Value |
|---|---|
| Controller | ESP32 DevKit V1 |
| Sensor | MPU6050 |
| Communication Protocol | I2C |
| MPU6050 Address | 0x68 |
| SDA | GPIO 21 |
| SCL | GPIO 22 |
| I2C Clock | 100 kHz |
| Serial Monitor Baud Rate | 115200 |
| Wireless Communication | Bluetooth Low Energy, with compatible HID firmware |

## 6. Important Notes

1. Confirm the voltage requirements of the MPU6050 breakout board before powering it.
2. The MPU6050 sensor chip uses 3.3V logic.
3. The supplied diagnostic code reads selected MPU6050 registers; it is not the complete Bluetooth mouse firmware.
4. Cursor movement requires additional sensor-processing and BLE HID code.
5. Calibrate the sensor before using it for cursor control.
6. Secure the MPU6050 in a fixed orientation to ensure consistent movement detection.
7. Configure GPIO 32 and GPIO 33 according to the actual button wiring.