# COMPONENT LIST
# Joystick-Controlled LEDs Using Arduino Nano

## 1. Hardware Components

| S. No. | Component Name | Quantity | Purpose |
|---|---|---:|---|
| 1 | Arduino Nano | 1 | Main microcontroller |
| 2 | Joystick Module | 1 | Detects horizontal and vertical movement |
| 3 | Green LED | 1 | Directional indication |
| 4 | Red LED | 1 | Directional indication |
| 5 | Yellow LED | 1 | Directional indication |
| 6 | Blue LED | 1 | Directional indication |
| 7 | White LED | 1 | Centre indication |
| 8 | 220Ω Resistors | 5 | Limits current through the LEDs |
| 9 | Breadboard | 1 | Circuit assembly |
| 10 | Jumper Wires | As required | Electrical connections |
| 11 | USB Cable | 1 | Programming and power supply |

*LED colours are suggested for the component list; use the actual LED colours in your model.*

## 2. Main Component Functions

### Arduino Nano
Acts as the main controller. It reads joystick analog values and controls the five LEDs according to the programmed conditions.

### Joystick Module
Provides two analog signals:
- VRx: Horizontal movement.
- VRy: Vertical movement.

### LEDs
Five LEDs represent the five joystick positions:
- Up
- Right
- Left
- Centre
- Down

### 220Ω Resistors
Limit current through the LEDs and help protect them from excessive current.

### Breadboard
Provides a platform for assembling and testing the circuit.

### Jumper Wires
Connect the joystick and LEDs to the Arduino Nano.

### USB Cable
Used to upload the program and power the Arduino during development.

## 3. Pin Connections

### Joystick Module

| Joystick Pin | Arduino Nano |
|---|---|
| VCC | 5V, if supported |
| GND | GND |
| VRx | A0 |
| VRy | A1 |
| SW | Not used |

### LED Connections

| LED Position | Arduino Nano Pin |
|---|---|
| Up | D2 |
| Right | D3 |
| Left | D4 |
| Middle | D5 |
| Down | D6 |

Connect each LED through an individual 220Ω resistor. Connect all LED cathodes to GND.

## 4. Program Parameters

| Parameter | Value |
|---|---:|
| Centre X Calibration | 785 |
| Centre Y Calibration | 785 |
| Dead Zone | 120 |
| Serial Monitor Baud Rate | 9600 |
| Loop Delay | 50 ms |

## 5. Software Requirements

- Arduino IDE
- Arduino Nano board support
- Arduino C/C++ programming language
- Serial Monitor

## 6. Working Sequence

1. The joystick generates X-axis and Y-axis analog signals.
2. Arduino Nano reads the signals through A0 and A1.
3. The program calculates the difference from the calibrated centre.
4. The dead-zone condition checks whether the joystick is at the centre.
5. The program identifies the dominant direction.
6. The corresponding LED turns ON.
7. The Serial Monitor displays the sensor readings.

## 7. Important Notes

1. The centre values 785 and 785 are the values used in the supplied program. Check the actual readings of your joystick at rest before using these values.
2. The dead-zone value is set to 120 and can be adjusted if the LEDs switch unexpectedly.
3. The supplied code selects the dominant axis during diagonal movement.
4. Use a separate 220Ω resistor for each LED.
5. The joystick SW pin is not used in the supplied program.