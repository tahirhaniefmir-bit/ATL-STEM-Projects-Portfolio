# Bluetooth-Controlled DC Motor Using Arduino

## 1. Project Title

**Bluetooth-Controlled DC Motor Using Arduino and L298N Motor Driver**

## 2. Abstract

This project controls the speed and direction of a DC motor wirelessly using Bluetooth communication. An Arduino receives commands from a smartphone through a Bluetooth serial module such as the HC-05 or HC-06. An L298N motor driver controls the motor, while a buzzer provides audible feedback when recognized commands are processed.

The system supports forward rotation, reverse rotation, stopping, preset speed settings, and incremental speed adjustment.

## 3. Introduction

Wireless motor control is useful in robotics, automation, and remote-controlled devices. This project uses an Arduino microcontroller and Bluetooth communication to operate a DC motor without a wired control connection to the smartphone.

The smartphone sends text commands to the Bluetooth module. The Arduino reads and interprets each command, then controls the motor driver's direction and PWM enable signals.

## 4. Objectives

- Control a DC motor wirelessly using a smartphone.
- Rotate the motor in forward and reverse directions.
- Start and stop the motor using Bluetooth commands.
- Adjust motor speed using PWM.
- Provide audible feedback using a buzzer.
- Demonstrate basic Arduino, serial communication, and motor-driver interfacing.

## 5. Components Required

| No. | Component | Quantity | Purpose |
|---:|---|---:|---|
| 1 | Arduino Uno or compatible board | 1 | Main controller |
| 2 | L298N motor driver module | 1 | Controls motor direction and power |
| 3 | Brushed DC motor (compatible with driver) | 1 | Motor being controlled |
| 4 | HC-05 or HC-06 Bluetooth serial module | 1 | Receives wireless commands |
| 5 | Buzzer | 1 | Audible feedback |
| 6 | Suitable DC motor power supply / battery | 1 | Supplies motor power |
| 7 | Jumper wires | As required | Electrical connections |
| 8 | Breadboard or terminal connectors | 1 set | Prototyping and wiring |
| 9 | USB cable | 1 | Programming the Arduino |
| 10 | Voltage-divider resistors | 2, if required | Protects Bluetooth RX input from 5 V logic |
| 11 | Smartphone with Bluetooth terminal app | 1 | Sends control commands |

**Hardware assumption:** This documentation assumes an L298N module because the supplied sketch uses the common `ENA`, `IN1`, and `IN2` control arrangement. Confirm the pinout and electrical ratings of the actual motor-driver module before wiring.

## 6. Hardware Connections

### 6.1 Arduino to L298N Motor Driver

| Arduino pin | L298N pin | Function |
|---|---|---|
| D2 | IN1 | Motor direction input 1 |
| D3 | IN2 | Motor direction input 2 |
| D5 (PWM) | ENA | Motor speed / enable control |
| GND | GND | Common signal ground |

Connect the motor to one output pair of the driver, typically OUT1 and OUT2.

### 6.2 Arduino to Buzzer

| Arduino pin | Buzzer connection |
|---|---|
| D4 | Positive / signal |
| GND | Negative |

Check whether the buzzer is active or passive and follow its polarity markings.

### 6.3 Arduino to HC-05 / HC-06 Bluetooth Module

The supplied sketch uses `Serial.begin(9600)`. On an Arduino Uno, hardware serial uses pins D0 and D1.

| Bluetooth module | Arduino Uno |
|---|---|
| TXD | D0 / RX |
| RXD | D1 / TX through a suitable voltage divider if required |
| GND | GND |
| VCC | Supply specified for the exact Bluetooth breakout board |

Bluetooth breakout boards vary. Check the board's voltage requirements; do not assume every module accepts 5 V on VCC. The Bluetooth module's RX input may require a reduced logic voltage from the Arduino TX pin.

### 6.4 Motor Power

- Connect the DC motor to the driver's motor output terminals.
- Connect a suitable external supply to the L298N motor-power input.
- Connect Arduino GND and motor-driver GND together.
- Configure the ENA jumper as required by the module. For PWM speed control from D5, the ENA jumper generally must be removed so D5 can control ENA.

**Important:** Never power the motor directly from an Arduino I/O pin. Use a supply and driver that meet the motor's voltage and current requirements.

## 7. Working Principle

1. The user connects a smartphone to the Bluetooth module.
2. The user sends a text command from a Bluetooth serial terminal application.
3. The Bluetooth module passes the received serial data to the Arduino.
4. The Arduino reads the command at 9600 baud.
5. The program checks the command and selects the requested action.
6. The Arduino sets IN1 and IN2 to select direction and writes a PWM value to ENA to control motor power.
7. The buzzer beeps when a recognized command is handled.

The sketch accepts commands terminated by a newline or carriage return. It also processes a command after approximately 150 ms without receiving another character, allowing use with apps that do not append line endings.

## 8. Bluetooth Command Reference

Commands are case-insensitive. The program trims surrounding whitespace and converts commands to lowercase.

| Action | Accepted commands | Result |
|---|---|---|
| Start / forward | `start`, `y`, `forward`, `f` | Runs forward at the stored speed setting |
| Reverse | `reverse`, `backward`, `back`, `r`, `g` | Runs in reverse at the stored speed setting |
| Stop | `stop`, `s` | Stops the motor |
| Set 50% speed | `50`, `speed50`, `speed 50`, `fifty` | Sets PWM to approximately 50% |
| Set 75% speed | `75`, `speed75`, `speed 75`, `seventy five` | Sets PWM to approximately 75% |
| Set 90% speed | `90`, `speed90`, `speed 90`, `ninety` | Sets PWM to approximately 90% |
| Increase speed | `increase`, `faster`, `u` | Increases PWM by 26, up to 255 |
| Decrease speed | `decrease`, `slower`, `d` | Decreases PWM by 26, down to 0 |

### Example command sequence

```text
forward
75
increase
reverse
stop
```

Send each command as a separate message. A line ending is supported but not required if the sender pauses for about 150 ms after the command.

## 9. Software Requirements and Setup

- Arduino IDE
- Arduino Uno board package
- Arduino USB cable
- Bluetooth serial terminal application
- Arduino programming language (C/C++)

### Upload and setup procedure

1. Install and open the Arduino IDE.
2. Connect the Arduino to the computer using USB.
3. Select the correct board and serial port.
4. Open the supplied sketch and upload it.
5. If using an Uno, disconnect the Bluetooth module from D0 and D1 during upload if it interferes with USB serial communication.
6. Complete the motor-driver, motor, buzzer, and Bluetooth wiring.
7. Connect a suitable motor power supply.
8. Pair the smartphone with the Bluetooth module.
9. Open a Bluetooth serial terminal application and connect to the module.
10. Set the terminal communication speed to 9600 baud and send a test command.

## 10. PWM Speed Control

The Arduino uses `analogWrite()` on pin D5 to generate a PWM signal for the driver's ENA input. The PWM range is 0 to 255.

| Requested setting | Approximate PWM value |
|---:|---:|
| 50% | 127–128 |
| 75% | 191 |
| 90% | 229 |
| 100% | 255 |

PWM duty cycle is not a direct measurement of motor RPM. Actual speed depends on motor characteristics, supply voltage, mechanical load, and driver voltage losses.

## 11. Program Operation

- `setup()` configures the motor and buzzer pins, stops the motor, starts serial communication at 9600 baud, and produces a startup beep.
- `loop()` collects incoming printable characters and processes commands when a line ending arrives or the input has been idle for approximately 150 ms.
- `processCommand()` compares the received text with supported command names and aliases.
- `setSpeedPercent()` converts a percentage into a PWM value.
- `applySpeed()` writes the PWM value to ENA only when the motor is marked as running.
- `stopMotor()` disables PWM and sets both direction inputs LOW.
- `beep()` generates a 2 kHz tone for approximately 100 ms.

## 12. Default Settings and Behavior

- Initial motor state: stopped.
- Initial PWM setting: 128 (approximately 50%).
- Serial baud rate: 9600.
- PWM output pin: D5.
- Direction pins: D2 and D3.
- Buzzer pin: D4.
- Speed commands change the stored speed setting but do not start a stopped motor.
- The selected speed is held in RAM while the board remains powered; it is not saved to non-volatile memory.
- Decreasing speed to zero stops the motor.

## 13. Testing Procedure

1. Check all wiring and ensure a common ground.
2. Confirm the motor supply matches the motor and driver ratings.
3. Confirm the ENA jumper is configured for external PWM control where required.
4. Upload the sketch.
5. Pair and connect the smartphone to the Bluetooth module.
6. Send `forward` and check the direction of rotation.
7. Send `reverse` and check that the motor changes direction.
8. Send `stop` and confirm that the motor stops.
9. Test the 50%, 75%, and 90% speed commands.
10. Test `increase` and `decrease`.
11. Confirm the buzzer provides feedback for recognized commands.

## 14. Applications

- Bluetooth-controlled robotic vehicles
- Educational robotics projects
- Wireless motor-control demonstrations
- Small automation prototypes
- Remote-controlled mechanical systems

## 15. Advantages

- Wireless operation from a smartphone
- Simple command-based control
- Forward and reverse rotation
- Adjustable PWM speed setting
- Audible feedback
- Low-cost educational prototype

## 16. Limitations

- Bluetooth operating range is limited.
- The project does not measure actual motor RPM.
- PWM percentage does not guarantee the same percentage of rated motor speed.
- No obstacle detection or automatic navigation is included.
- The L298N has voltage losses and may become hot under load.
- The sketch does not authenticate commands from connected Bluetooth devices.

## 17. Future Improvements

- Add an encoder for RPM measurement and closed-loop speed control.
- Add an emergency-stop command and a communication-loss timeout.
- Add an LCD or OLED to display motor status and speed setting.
- Develop a dedicated Android application.
- Add support for controlling multiple motors.
- Add current and temperature monitoring.
- Replace the L298N with a more efficient driver where appropriate.

## 18. Safety Precautions

- Do not connect the motor directly to Arduino GPIO pins.
- Use a motor supply that matches the motor and driver ratings.
- Ensure all grounds are connected together.
- Check polarity and wiring before applying power.
- Keep within the driver's voltage and current limits.
- Provide adequate ventilation for the motor driver.
- Secure the motor and keep hands, wires, and loose objects away from moving parts.
- Disconnect power before changing wiring.

## 19. Conclusion

The Bluetooth-Controlled DC Motor project demonstrates wireless motor operation using an Arduino, Bluetooth serial module, and L298N motor driver. A smartphone can send commands to start, stop, reverse, and adjust the motor's PWM setting. A buzzer provides audible feedback for recognized commands.

The project provides practical experience with Arduino programming, serial communication, PWM speed control, and motor-driver interfacing. It can be extended with sensors, displays, RPM feedback, and additional safety features.

## 20. License

Add a suitable open-source license before publishing or distributing the project.
