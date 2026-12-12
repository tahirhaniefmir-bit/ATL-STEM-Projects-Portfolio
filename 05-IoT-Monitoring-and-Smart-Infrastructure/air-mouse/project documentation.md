# PROJECT DOCUMENTATION
# ESP32 MPU6050 Bluetooth Air Mouse

**Project ID:** ATL-008

**Category:** Robotics and Control Systems

## 1. Introduction

A traditional computer mouse requires a flat surface for operation. A motion-controlled air mouse provides an alternative method of controlling a computer cursor through hand movements.

The ESP32 MPU6050 Bluetooth Air Mouse is an educational prototype that uses an MPU6050 accelerometer and gyroscope sensor to detect movement and an ESP32 microcontroller to process the sensor information.

The ESP32 can communicate with a computer through Bluetooth Low Energy Human Interface Device (BLE HID) functionality, allowing the device to operate as a wireless mouse when the appropriate HID firmware is installed.

## 2. Problem Statement

Conventional computer mice require physical contact with a surface. This project explores a wireless alternative in which hand movement can be used to control the computer cursor.

It demonstrates how motion sensors and wireless communication can be integrated to develop a motion-controlled input device.

## 3. Aim

To design and develop a wireless air mouse using an ESP32 and MPU6050 motion sensor for controlling a computer cursor through hand movements.

## 4. Objectives

- Interface the MPU6050 with the ESP32 using I2C.
- Read accelerometer and gyroscope data.
- Detect changes in hand orientation and movement.
- Process motion data using the ESP32.
- Implement Bluetooth HID mouse communication.
- Explore wireless cursor control.
- Understand motion sensing and embedded systems.

## 5. Hardware Components

1. ESP32 DevKit V1
2. MPU6050 Accelerometer and Gyroscope Module
3. Push Buttons
4. Jumper Wires
5. USB Cable
6. Suitable Power Supply

## 6. Block Diagram

**Hand Movement → MPU6050 Sensor → I2C Communication → ESP32 Processing → Bluetooth HID → Computer Cursor**

The MPU6050 detects movement and orientation changes. The ESP32 processes the sensor readings and, when running compatible BLE HID firmware, sends mouse-control information to a paired computer.

## 7. Working Principle

### Step 1: Sensor Initialization

The ESP32 initializes the I2C communication interface and communicates with the MPU6050 sensor.

The default MPU6050 I2C address used in the supplied program is `0x68`.

### Step 2: Motion Detection

The MPU6050 contains:

- A three-axis accelerometer.
- A three-axis gyroscope.

The accelerometer measures acceleration along the X, Y, and Z axes. The gyroscope measures angular velocity around these axes.

### Step 3: I2C Communication

The ESP32 communicates with the MPU6050 through the I2C interface.

The supplied program uses:

- SDA: GPIO 21
- SCL: GPIO 22
- I2C clock: 100 kHz

### Step 4: Motion Processing

The ESP32 reads sensor measurements and processes them to determine changes in movement and orientation.

For practical cursor control, the firmware needs calibration, filtering, sensitivity adjustment, and conversion of sensor movement into cursor displacement.

### Step 5: Bluetooth Communication

With compatible BLE HID mouse firmware installed, the ESP32 can transmit mouse movement and button commands to a paired computer.

### Step 6: Button Control

The additional push buttons connected to GPIO 32 and GPIO 33 can be programmed for functions such as clicking, enabling or disabling motion control, or selecting operating modes.

Their exact functions depend on the final firmware.

## 8. Circuit Connections

### MPU6050 to ESP32

| MPU6050 Pin | ESP32 DevKit V1 |
|---|---|
| VCC | 3.3V, if supported by the breakout |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |
| AD0 | GND for address 0x68, if required |
| INT | Optional; not used in the supplied diagnostic sketch |

### Push Buttons

| Button | ESP32 Pin |
|---|---|
| Button 1 | GPIO 32 |
| Button 2 | GPIO 33 |

For a simple active-LOW button arrangement, connect one side of each button to its GPIO pin and the other side to GND. Configure the pins as `INPUT_PULLUP` in the firmware.

**Important:** Check the voltage requirements of your particular MPU6050 breakout board. The sensor chip itself operates at 3.3V. Use a suitable 3.3V-compatible I2C connection.

## 9. Software Requirements

- Arduino IDE
- ESP32 board package
- Wire library
- MPU6050 library, if using a library-based implementation
- Compatible BLE HID mouse library
- Arduino C/C++ programming language

The supplied register-analysis program uses the Wire library and directly reads MPU6050 registers.

## 10. MPU6050 Register Analysis Program

The following program checks whether the MPU6050 is communicating with the ESP32 and reads selected configuration registers.

```cpp
#include <Wire.h>

#define MPU 0x68

byte readReg(byte reg) {
  Wire.beginTransmission(MPU);
  Wire.write(reg);

  if (Wire.endTransmission(false) != 0)
    return 0xFF;

  Wire.requestFrom(MPU, (uint8_t)1);

  if (Wire.available())
    return Wire.read();

  return 0xFF;
}

void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22);
  Wire.setClock(100000);

  delay(500);

  Serial.println("\nMPU REGISTER ANALYSIS");

  byte registers[] = {
    0x75,  // WHO_AM_I
    0x6B,  // PWR_MGMT_1
    0x6C,  // PWR_MGMT_2
    0x1A,  // CONFIG
    0x1B,  // GYRO_CONFIG
    0x1C,  // ACCEL_CONFIG
    0x3A   // INT_STATUS
  };

  for (int i = 0; i < 7; i++) {
    byte value = readReg(registers[i]);

    Serial.print("Register 0x");
    Serial.print(registers[i], HEX);
    Serial.print(" = 0x");
    Serial.println(value, HEX);
  }
}

void loop() {
}
```

### Explanation of the Program

| Code / Register | Purpose |
|---|---|
| `#include <Wire.h>` | Includes the I2C communication library |
| `#define MPU 0x68` | Defines the MPU6050 I2C address |
| `Wire.begin(21, 22)` | Initializes I2C using SDA 21 and SCL 22 |
| `Wire.setClock(100000)` | Sets the I2C clock to 100 kHz |
| `0x75` | WHO_AM_I register |
| `0x6B` | Power management register 1 |
| `0x6C` | Power management register 2 |
| `0x1A` | Configuration register |
| `0x1B` | Gyroscope configuration register |
| `0x1C` | Accelerometer configuration register |
| `0x3A` | Interrupt status register |

### Testing Procedure

1. Connect the MPU6050 to the ESP32.
2. Upload the register-analysis program.
3. Open the Serial Monitor.
4. Set the baud rate to 115200.
5. Observe the register values printed by the ESP32.
6. Check whether the sensor responds at address `0x68`.

The WHO_AM_I register of a genuine MPU6050 normally returns `0x68`. A value of `0xFF` from this program generally indicates that the register read failed, often because the sensor did not acknowledge the I2C transaction.

**Important:** This sketch is only for sensor communication and register testing. It does not configure the sensor for full motion tracking or send Bluetooth mouse commands.

## 11. Expected System Operation

| Stage | Expected Operation |
|---|---|
| Power ON | ESP32 starts |
| Sensor initialization | MPU6050 communication begins |
| Register testing | Sensor registers are read and printed |
| Motion detection | MPU6050 measures hand movement |
| Motion processing | ESP32 calculates cursor movement when full firmware is installed |
| Bluetooth HID | Compatible firmware sends mouse commands to the computer |
| Button input | Configured buttons perform their assigned functions |

## 12. Applications

- Wireless computer cursor control
- Presentation and lecture control
- Motion-controlled interfaces
- Assistive technology demonstrations
- Human-computer interaction
- Robotics and embedded systems education

## 13. Advantages

- Wireless operation.
- Portable and compact design.
- Natural hand movement-based control.
- Combines accelerometer and gyroscope sensing.
- Provides practical experience with ESP32 and I2C.
- Demonstrates Bluetooth HID technology.

## 14. Limitations

- Cursor movement depends on sensor calibration and processing.
- Gyroscope readings can drift over time.
- Accelerometer readings can be affected by sudden movement and vibration.
- Bluetooth HID support depends on compatible firmware and the selected ESP32 board.
- The register-analysis program does not provide complete air mouse functionality.

## 15. Safety and Technical Precautions

- Verify the MPU6050 breakout board's power requirements.
- Check SDA and SCL connections before powering the circuit.
- Avoid short circuits on the ESP32.
- Secure the sensor firmly to the device so that its orientation remains consistent.
- Calibrate the sensor before using motion-based cursor control.
- Keep the USB cable and other wires away from moving parts.

## 16. Future Improvements

- Add motion calibration at startup.
- Implement complementary or other suitable sensor filtering.
- Add adjustable cursor sensitivity.
- Add left-click and right-click controls.
- Add a motion-lock or emergency-stop function.
- Develop a rechargeable battery-powered enclosure.
- Add multi-computer switching support.
- Improve cursor stability and reduce unwanted movement.

## 17. Conclusion

The ESP32 MPU6050 Bluetooth Air Mouse demonstrates how a motion sensor and wireless microcontroller can be used to develop an alternative computer input device.

The project introduces students to accelerometers, gyroscopes, I2C communication, embedded programming, sensor calibration, and Bluetooth HID technology.

The supplied register-analysis program provides an initial diagnostic step for verifying communication with the MPU6050 before developing or testing the complete air mouse firmware.

This project is intended for educational demonstrations and STEM learning.