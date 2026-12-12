PROJECT DOCUMENTATION

Electronic Voting Log System

Project ID: ATL-005

Category: Arduino and Electronics

1. Introduction

Electronic voting systems demonstrate how electronic devices and microcontrollers can be used to record and process voting inputs.

The Electronic Voting Log System is an Arduino-based educational prototype that accepts voting selections through a keypad. An OLED display provides instructions and feedback, while a buzzer indicates successful input registration.

A Bluetooth module enables wireless transmission of voting information to a paired device for monitoring and logging.

2. Problem Statement

Traditional manual voting demonstrations require paper-based recording and manual counting.

This project demonstrates how voting inputs can be collected electronically, processed by a microcontroller, and communicated wirelessly.

3. Aim

To design and develop an Arduino-based electronic voting demonstration system using a keypad, OLED display, buzzer, and Bluetooth module.

4. Objectives

- Accept voting inputs through a keypad.
- Process voting selections using Arduino UNO.
- Display voting instructions and feedback.
- Provide audio confirmation through a buzzer.
- Transmit voting information using Bluetooth.
- Demonstrate electronic voting and data logging concepts.

5. Hardware Components

1. Arduino UNO
2. Bluetooth Module
3. OLED Display
4. Keypad
5. Buzzer
6. Jumper Wires
7. USB Cable
8. Suitable power supply

6. Block Diagram

Keypad → Arduino UNO → Vote Processing → OLED Display

Arduino UNO → Buzzer

Arduino UNO ↔ Bluetooth Module ↔ Paired Mobile/Computer

The Arduino UNO acts as the central processing unit and coordinates the input, display, audio feedback, and wireless communication.

7. Working Principle

Step 1: System Initialization

The Arduino initializes the OLED display, keypad, buzzer, and Bluetooth module.

Step 2: Voting Instructions

The OLED displays the available voting options and instructions.

Step 3: User Input

The user selects a voting option using the keypad.

Step 4: Input Processing

The Arduino reads the keypad input and processes the selection according to the programmed voting logic.

Step 5: Vote Registration

The selected option is registered in the program's voting records.

Step 6: Audio Feedback

The buzzer produces a sound to indicate that the input has been registered.

Step 7: Display Feedback

The OLED displays a confirmation message or the next instruction.

Step 8: Bluetooth Communication

The Bluetooth module transmits the voting information to a paired device for monitoring and logging.

8. Suggested Pin Connections

The following is a suggested arrangement. Exact connections depend on your keypad and Bluetooth module.

Component| Arduino UNO Pin
Keypad Rows| Digital pins D2, D3, D4, D5
Keypad Columns| Digital pins D6, D7, D8, D9
OLED SDA| A4
OLED SCL| A5
Bluetooth TXD| Arduino RX pin, through suitable logic protection
Bluetooth RXD| Arduino TX pin, through a voltage divider if required
Buzzer Positive| D10, if within pin current limits
Buzzer Negative| GND

Important connection notes:

- Many OLED modules use I2C communication and operate at 0x3C, but check your module.
- Bluetooth module RX logic may require 3.3V-level input. Do not assume it is 5V tolerant.
- On an Arduino UNO, D0 and D1 are shared with USB serial communication. A suitable software serial arrangement may be preferable for Bluetooth.
- Use a transistor driver if the buzzer requires more current than an Arduino pin can safely provide.

9. Software Requirements

- Arduino IDE
- Arduino UNO board package
- Suitable keypad library
- Adafruit GFX and compatible OLED library, if using an SSD1306 display
- SoftwareSerial library, if used for Bluetooth
- Arduino C/C++ programming language

10. Expected Output

Action| Expected Response
System switched ON| OLED displays welcome message
Keypad selection| Arduino reads the selected option
Valid voting input| Vote is registered
Vote registered| Buzzer gives confirmation
Voting input processed| OLED displays status
Bluetooth connected| Voting information can be transmitted

11. Applications

- Classroom voting demonstrations
- School election simulations
- ATL STEM exhibitions
- Electronic voting education
- Wireless data logging demonstrations
- Embedded systems projects

12. Advantages

- Simple keypad-based operation.
- Instant feedback through OLED and buzzer.
- Demonstrates wireless communication.
- Reduces manual recording in a demonstration.
- Provides practical experience with Arduino programming.

13. Limitations

- The prototype is not designed for real public elections.
- Bluetooth communication has limited range.
- The reliability of voting records depends on the software and storage method.
- No certified voter identity verification or election-grade security is provided.

14. Safety and Technical Precautions

- Verify the operating voltage of every module.
- Use suitable voltage-level protection for Bluetooth RX.
- Avoid connecting a high-current buzzer directly to an Arduino pin.
- Check all keypad connections before powering the system.
- Do not disconnect power while modifying circuit connections.
- Keep the system's voting records protected during demonstrations.

15. Future Improvements

- Add a secure demonstration login system.
- Add EEPROM or external memory for persistent vote records.
- Display candidate-wise vote counts.
- Develop a Bluetooth-connected mobile monitoring application.
- Add password-protected result access.
- Add a facility to export voting logs.

16. Conclusion

The Electronic Voting Log System demonstrates the integration of a keypad, microcontroller, OLED display, buzzer, and Bluetooth communication module.

It helps students understand electronic input processing, digital displays, wireless communication, and basic data logging through a practical STEM project.

This prototype is intended for educational demonstrations and not for conducting legally binding elections.