# Bluetooth-Controlled DC Motor

A simple Arduino project that controls a brushed DC motor over Bluetooth
serial commands. The sketch supports forward, reverse, stop, preset
speed levels, and incremental speed adjustment. A buzzer provides a
short beep when a recognized command is handled.

## 1. Project overview

The Arduino receives text commands over its serial interface from a
Bluetooth module or another serial terminal. It uses two motor-driver
direction inputs and one PWM enable pin to control the motor.

### Features

-   Start the motor (`start` or `y`)
-   Run forward (`forward` or `f`)
-   Run in reverse (`reverse`, `backward`, `back`, `r`, or `g`)
-   Stop the motor (`stop` or `s`)
-   Select 50%, 75%, or 90% speed
-   Increase or decrease speed in steps
-   Audible buzzer feedback for recognized commands
-   Accept commands terminated by a newline, carriage return, or a short
    pause after the last character

## 2. Hardware and component list

  --------------------------------------------------------------------------
                   No. Component                    Quantity Purpose / notes
  -------------------- ---------------- -------------------- ---------------
                     1 Arduino Uno or                      1 Runs the
                       compatible board                      control program

                     2 L298N dual                          1 Drives the DC
                       H-bridge motor                        motor; use one
                       driver module                         motor channel

                     3 Brushed DC motor                    1 Motor being
                                                             controlled;
                                                             select a motor
                                                             compatible with
                                                             the driver

                     4 HC-05 / HC-06                       1 Receives
                       Bluetooth serial                      commands
                       module                                wirelessly from
                                                             a phone or
                                                             controller

                     5 Active or                           1 Audible command
                       passive buzzer                        feedback

                     6 External motor                      1 Must match the
                       power supply                          motor's rated
                                                             voltage and
                                                             current

                     7 Jumper wires                As needed Signal and
                                                             power
                                                             connections

                     8 Breadboard or                   1 set Prototyping and
                       screw-terminal                        connections
                       wiring                                

                     9 USB cable                           1 Programming and
                                                             powering the
                                                             Arduino during
                                                             setup

                    10 Resistors for a          2, if needed Protects the
                       voltage divider                       Bluetooth
                                                             module RX input
                                                             from a 5 V
                                                             Arduino TX
                                                             signal
  --------------------------------------------------------------------------

**Important:** The L298N is assumed because the sketch uses the common
`ENA`, `IN1`, and `IN2` control arrangement. A different driver may use
different wiring or logic. Check its datasheet before connecting
anything.

## 3. Pin connections

### Arduino-to-motor-driver and buzzer

  Arduino pin   Connects to                    Function
  ------------- ------------------------------ -------------------------
  D2            L298N IN1                      Motor direction input 1
  D3            L298N IN2                      Motor direction input 2
  D5 (PWM)      L298N ENA                      Motor speed control
  D4            Buzzer signal / positive       Beep feedback
  GND           Driver GND and buzzer ground   Common signal ground

Connect the motor to one output pair on the L298N (commonly OUT1 and
OUT2). Connect the motor supply to the driver's motor-power input,
following the module's voltage and grounding requirements.

### Bluetooth serial connection

The sketch uses `Serial` at **9600 baud**, which on an Arduino Uno means
hardware serial pins:

  -----------------------------------------------------------------------
  Bluetooth module                    Arduino Uno
  ----------------------------------- -----------------------------------
  TXD                                 D0 / RX

  RXD                                 D1 / TX, through a suitable voltage
                                      divider if the module RX is not 5 V
                                      tolerant

  GND                                 GND

  VCC                                 Supply voltage specified for your
                                      exact Bluetooth breakout board
  -----------------------------------------------------------------------

Bluetooth modules differ in their input-voltage requirements. Do not
assume every module's VCC pin accepts 5 V. Check the board
documentation.

**Uno programming note:** D0 and D1 are also used by USB serial
communication. Disconnect the Bluetooth module from D0/D1 while
uploading a sketch, or use a software-serial implementation on other
pins if you want to keep USB serial available.

## 4. Power and wiring precautions

-   Do not power a motor directly from an Arduino I/O pin.
-   Use a motor supply that matches the motor and driver ratings.
-   Connect Arduino GND and motor-driver GND together so the control
    signals have a common reference.
-   Check the L298N module's jumper arrangement. For PWM speed control
    on ENA, the ENA enable jumper generally needs to be removed and D5
    connected to ENA. Follow the exact module's instructions.
-   Verify polarity and wiring before powering the circuit.
-   Secure the motor and keep fingers, wires, and loose objects away
    from moving parts.
-   Do not exceed the motor driver's voltage or current ratings; the
    L298N can dissipate significant heat.

## 5. Software requirements and setup

1.  Install the Arduino IDE.
2.  Connect the Arduino board to your computer with USB.
3.  Select the correct board and COM/serial port in the Arduino IDE.
4.  Paste the project sketch into a new Arduino sketch.
5.  Upload the sketch. Disconnect Bluetooth from D0/D1 during upload on
    an Uno if it interferes.
6.  Wire the motor driver, motor, buzzer, Bluetooth module, and power
    supply as described above.
7.  Pair the phone with the Bluetooth module (commonly HC-05/HC-06;
    pairing steps and PIN depend on the module).
8.  Open a Bluetooth serial terminal app and connect to the module.
9.  Set the terminal to **9600 baud** and send one of the commands
    below.

The phone app should send plain text. A newline is optional: the sketch
processes a command after a line ending or after approximately 150 ms
without receiving another character.

## 6. Bluetooth command reference

Commands are case-insensitive because the sketch converts incoming text
to lowercase and trims surrounding whitespace.

  -----------------------------------------------------------------------
  Action                  Accepted commands       Result
  ----------------------- ----------------------- -----------------------
  Start / forward         `start`, `y`,           Runs motor forward at
                          `forward`, `f`          the current speed
                                                  setting

  Reverse                 `reverse`, `backward`,  Runs motor in reverse
                          `back`, `r`, `g`        at the current speed
                                                  setting

  Stop                    `stop`, `s`             Disables motor output
                                                  and sets both direction
                                                  inputs LOW

  Set 50%                 `50`, `speed50`,        Sets PWM speed to
                          `speed 50`, `fifty`     approximately 50%

  Set 75%                 `75`, `speed75`,        Sets PWM speed to
                          `speed 75`,             approximately 75%
                          `seventy five`          

  Set 90%                 `90`, `speed90`,        Sets PWM speed to
                          `speed 90`, `ninety`    approximately 90%

  Increase speed          `increase`, `faster`,   Adds 26 to the PWM
                          `u`                     value, up to 255

  Decrease speed          `decrease`, `slower`,   Subtracts 26 from the
                          `d`                     PWM value, down to 0
  -----------------------------------------------------------------------

### Example command sequence

``` text
forward
75
increase
reverse
stop
```

Each command should be sent as a separate message. The sketch also
accepts a command without a line ending if the sender pauses for about
150 ms.

## 7. How the program works

-   `setup()` configures the motor-driver and buzzer pins, stops the
    motor, starts serial communication at 9600 baud, and beeps once.
-   `loop()` collects incoming printable characters. It processes a
    command when it sees a line ending or when the input has been idle
    for about 150 ms.
-   `processCommand()` matches the received text against supported
    aliases and performs the requested action.
-   `setSpeedPercent()` converts a percentage to an 8-bit PWM value
    using Arduino's `map()` function.
-   `applySpeed()` writes the current PWM value to ENA only when the
    motor is marked as running.
-   `stopMotor()` disables PWM and sets both direction inputs LOW.
-   `beep()` generates a 2 kHz tone for approximately 100 ms.

## 8. Default settings and behavior

-   Initial PWM value: `128` (approximately 50% of the 0--255 PWM
    range).
-   Initial motor state: stopped.
-   Serial speed: `9600` baud.
-   PWM output: Arduino `analogWrite()` on D5.
-   Speed changes are retained in the variable while the board remains
    powered; they are not saved to non-volatile memory.
-   Selecting a speed does not start a stopped motor. It changes the
    stored speed setting for the next start or direction command.
-   If speed is reduced to zero using `decrease`, the motor is stopped.

## 9. Testing checklist

-   [ ] Confirm all grounds are connected together.
-   [ ] Confirm the motor supply matches the motor and driver ratings.
-   [ ] Confirm ENA is connected to PWM pin D5 and the ENA jumper is
    configured correctly.
-   [ ] Upload the sketch with Bluetooth disconnected from Uno pins
    D0/D1 if necessary.
-   [ ] Pair and connect to the Bluetooth module.
-   [ ] Confirm the serial terminal is set to 9600 baud.
-   [ ] Test `forward` with the motor safely secured.
-   [ ] Test `reverse` and verify the expected direction.
-   [ ] Test `stop`.
-   [ ] Test the 50%, 75%, and 90% presets.
-   [ ] Test `increase` and `decrease`.
-   [ ] Confirm the buzzer beeps on recognized commands.

## 10. Troubleshooting

  -----------------------------------------------------------------------
  Problem                             Things to check
  ----------------------------------- -----------------------------------
  No Bluetooth response               Confirm pairing, connection, 9600
                                      baud, module power, and TX/RX
                                      cross-connection

  Sketch will not upload              Disconnect Bluetooth from D0/D1 on
                                      an Uno and retry

  Motor does not move                 Check motor supply, common ground,
                                      driver enable jumper, motor output
                                      wiring, and driver ratings

  Motor runs only at full speed       Check that ENA is connected to D5
                                      and the ENA jumper is removed when
                                      required for PWM

  Direction is opposite               Swap the motor output wires or
                                      change the direction logic

  Arduino resets when motor starts    Use an appropriately rated motor
                                      supply, improve power wiring, and
                                      avoid powering the motor from the
                                      Arduino 5 V rail

  Buzzer is silent                    Check buzzer polarity/type and the
                                      D4 connection; `tone()` is suitable
                                      for common passive buzzers
  -----------------------------------------------------------------------

## 11. Limitations and possible improvements

-   The code does not provide a motor speed sensor or closed-loop RPM
    control. PWM percentage is not a guaranteed motor RPM percentage.
-   There is no command authentication; anyone connected to the
    Bluetooth serial module may be able to control the motor.
-   The sketch uses Arduino `String` objects. For long-running or
    memory-constrained projects, a fixed-size character buffer can be
    more robust.
-   The 150 ms idle timeout may split commands if a Bluetooth sender
    transmits characters slowly. Increase the timeout or use a
    line-ending protocol if needed.
-   Consider adding a startup safety interlock, command timeout,
    emergency stop, and current/temperature protection for a practical
    installation.

## 12. License

Add your preferred license before publishing or distributing this
project.
