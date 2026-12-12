# HARDWARE COMPONENT LIST
## Project: Wireless Home Automation System

| S.No. | Component Name | Quantity | Purpose |
|---|---|---:|---|
| 1 | Arduino UNO | 1 | Main controller |
| 2 | HC-05 Bluetooth Module | 1 | Wireless communication |
| 3 | 5V Single Channel Relay Module | 1 | Appliance switching |
| 4 | DC Bulb (low voltage) | 1 | Output/load demonstration |
| 5 | Bulb Holder | 1 | Holds the bulb |
| 6 | Breadboard | 1 | Circuit connections |
| 7 | Jumper Wires | As required | Electrical connections |
| 8 | USB Cable | 1 | Arduino programming and power |
| 9 | External Power Supply | 1 (if required) | Power supply |
| 10 | Resistors (1kΩ and 2kΩ) | 1 each | Bluetooth RX voltage divider |

## COMPONENT DETAILS

### 1. Arduino UNO
Acts as the main processing unit. It receives commands from the Bluetooth module and controls the relay.

### 2. HC-05 Bluetooth Module
Provides wireless serial communication between a smartphone and Arduino UNO.

### 3. Relay Module
Works as an electrically controlled switch to turn the connected bulb ON or OFF.

### 4. Bulb
Acts as the electrical load and demonstrates the operation of the home automation system.

### 5. Breadboard and Jumper Wires
Used to establish temporary electrical connections between components.

### 6. Voltage Divider Resistors
Protect the HC-05 RXD pin from the Arduino UNO's 5V TX signal.

## REQUIRED SOFTWARE

- Arduino IDE
- Bluetooth Terminal Application (Android)
- Arduino C/C++ programming

## CONNECTION SUMMARY

| Component | Pin | Arduino UNO |
|---|---|---|
| HC-05 | VCC | 5V |
| HC-05 | GND | GND |
| HC-05 | TXD | D10 |
| HC-05 | RXD | D11 through voltage divider |
| Relay | VCC | 5V |
| Relay | GND | GND |
| Relay | IN | D7 |

## PROJECT DETAILS

Project Name: Wireless Home Automation System

Controller: Arduino UNO

Communication: Bluetooth

Output: Bulb ON/OFF

Designed and Documented by: Er. Tahir