# COMPONENT LIST
# RFID-Based Library Management System

**Project ID:** ATL-006

**Category:** Arduino and Electronics

## 1. Hardware Components

| S. No. | Component Name | Quantity | Purpose |
|---|---|---:|---|
| 1 | Arduino UNO | 1 | Main microcontroller |
| 2 | MFRC522 RFID Reader Module | 1 | Reads RFID tag identification numbers |
| 3 | RFID Tags or Cards | As required | Unique identification for each book |
| 4 | Red LED | 1 | Indicates book issue or error status |
| 5 | Green LED | 1 | Indicates book return status |
| 6 | Buzzer | 1 | Provides audio feedback |
| 7 | LED Resistors | 2 | Limit LED current |
| 8 | Jumper Wires | As required | Electrical connections |
| 9 | USB Cable | 1 | Programming and power |
| 10 | Suitable Logic-Level Converter | 1 | Protects RC522 inputs from UNO 5V logic |

## 2. Main Component Functions

### Arduino UNO
Acts as the central controller. It reads RFID data, checks book status, updates records, and controls the LEDs and buzzer.

### MFRC522 RFID Reader
Reads the unique identification number of an RFID tag or card attached to a book.

### RFID Tags
Each book is assigned a registered RFID tag for identification.

### Red LED
Indicates that a book has been issued or that an invalid tag has been scanned.

### Green LED
Indicates successful book return.

### Buzzer
Provides audio feedback for book issue, return, and invalid-tag events.

### EEPROM Memory
Stores book availability status so that records can be retained after power is switched OFF.

## 3. Suggested Pin Connections

| Component Pin | Arduino UNO Pin |
|---|---|
| RFID SDA / SS | D10 |
| RFID SCK | D13 |
| RFID MOSI | D11 |
| RFID MISO | D12 |
| RFID RST | D9 |
| RFID VCC | 3.3V |
| RFID GND | GND |
| Red LED Anode (+) | D5 through resistor |
| Green LED Anode (+) | D6 through resistor |
| LED Cathodes (-) | GND |
| Buzzer Positive (+) | D7, if within pin current limits |
| Buzzer Negative (-) | GND |

**Note:** RFID IRQ is not connected. Use a suitable logic-level converter on the UNO-to-RC522 signals. Never supply 5V to the RC522 VCC pin.

## 4. Software Requirements

- Arduino IDE
- Arduino UNO Board Package
- MFRC522 Library
- SPI Library
- EEPROM Library
- Arduino C/C++ Programming Language

## 5. Working Sequence

1. Scan a book's RFID tag.
2. Read its unique identification number.
3. Verify the UID against registered book records.
4. Check the book's current availability status.
5. Update the status as issued or returned.
6. Activate the appropriate LED and buzzer indication.
7. Save the updated status in EEPROM.

## 6. Important Notes

1. Register the UID of every book before using the system.
2. The system identifies book tags only; it does not identify borrowers.
3. The MFRC522 module requires a 3.3V supply.
4. Use suitable logic-level conversion between the 5V Arduino UNO and 3.3V RFID module.
5. Use current-limiting resistors for both LEDs.
6. Use a transistor driver if the buzzer exceeds the Arduino pin's current capability.
7. EEPROM has limited storage capacity and write endurance.