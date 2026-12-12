COMPONENT LIST

Electronic Voting Log System

Project ID: ATL-005

Category: Arduino and Electronics

1. Hardware Components

S. No.| Component Name| Quantity| Purpose
1| Arduino UNO| 1| Main microcontroller
2| Bluetooth Module| 1| Wireless communication and voting-log transmission
3| OLED Display| 1| Displays instructions and voting status
4| Matrix Keypad| 1| Accepts voting selections
5| Buzzer| 1| Provides audio confirmation
6| Jumper Wires| As required| Electrical connections
7| USB Cable| 1| Programming and power
8| Suitable Power Supply| 1| Powers the project
9| Resistors or Voltage Divider| As required| Protects Bluetooth RX input from excessive voltage
10| Transistor Driver| If required| Drives a buzzer that exceeds Arduino pin current limits

2. Main Component Functions

Arduino UNO

Acts as the central controller and processes keypad inputs.

Bluetooth Module

Provides wireless communication between the Arduino and a paired mobile phone or computer.

OLED Display

Displays voting instructions, selections, and confirmation messages.

Keypad

Allows users to enter their voting selections.

Buzzer

Produces an audio indication when a voting input is registered.

3. Suggested Pin Connections

Component| Arduino UNO Pin
Keypad Row 1| D2
Keypad Row 2| D3
Keypad Row 3| D4
Keypad Row 4| D5
Keypad Column 1| D6
Keypad Column 2| D7
Keypad Column 3| D8
Keypad Column 4| D9
OLED SDA| A4
OLED SCL| A5
Buzzer Positive| D10, if suitable
Buzzer Negative| GND
Bluetooth TXD| Arduino software-serial RX
Bluetooth RXD| Arduino software-serial TX through suitable voltage protection

4. Software Requirements

- Arduino IDE
- Arduino UNO Board Package
- Keypad Library
- OLED Display Library
- SoftwareSerial Library, if required
- Arduino C/C++ Programming Language

5. Important Notes

1. Confirm whether your keypad is a 4×4 or 4×3 model before finalizing the pin connections.
2. Check the Bluetooth module's operating voltage and RX input requirements.
3. Use a voltage divider or suitable logic-level converter where required.
4. Use a transistor driver for a buzzer if its current requirement exceeds the Arduino pin rating.
5. Confirm the OLED display controller and I2C address.
6. The project is an educational voting demonstration, not an election-grade voting machine.