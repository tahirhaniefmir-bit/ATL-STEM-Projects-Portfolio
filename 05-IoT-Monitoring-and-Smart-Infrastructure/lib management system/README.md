# ATL-006: RFID-Based Library Management System

## Project Overview

The RFID-Based Library Management System is an Arduino-based project designed to demonstrate the electronic management of library books using Radio Frequency Identification (RFID) technology.

The system uses an Arduino UNO and an RFID reader to identify books through their RFID tags. Each book is registered in the system using its unique RFID identification number.

The Arduino checks whether a scanned book is currently available or already issued. It updates the book's status and provides feedback through red and green LEDs and a buzzer. The book status is stored in the Arduino's EEPROM memory so that it can be retained even after the power is switched OFF.

## Project Information

| Detail | Description |
|---|---|
| Project ID | ATL-006 |
| Project Name | RFID-Based Library Management System |
| Category | Arduino and Electronics |
| Project Type | Library Automation |
| Microcontroller | Arduino UNO |
| RFID Module | MFRC522 (RC522) |
| Storage | Arduino EEPROM |
| Indicators | Red LED and Green LED |
| Audio Output | Buzzer |

## Objectives

- Develop a simple RFID-based library management system.
- Identify books using unique RFID tags.
- Maintain book issue and return status.
- Store book records in Arduino EEPROM.
- Provide visual feedback using LEDs.
- Provide audio feedback using a buzzer.
- Demonstrate the use of RFID technology in library automation.

## Working Principle

1. Each book is assigned a registered RFID tag.
2. The RFID reader scans the tag attached to a book.
3. Arduino UNO reads the unique identification number (UID).
4. The program checks whether the scanned book is registered.
5. If the book is available, the system marks it as issued.
6. If the book is already issued, the system marks it as returned.
7. The red and green LEDs and buzzer indicate the operation status.
8. The updated book status is saved in EEPROM memory.

## System Indications

| Condition | LED Indication | Buzzer |
|---|---|---|
| Book issued | Red LED ON | One short beep |
| Book returned | Green LED ON | Two short beeps |
| Unregistered book | Red LED blinking | Three long beeps |

## Main Features

- RFID-based book identification
- Automatic issue and return status management
- Unique RFID tag recognition
- EEPROM-based record storage
- LED status indication
- Buzzer-based audio feedback
- No manual book ID entry required

## Applications

- School libraries
- College libraries
- Small library management demonstrations
- Book inventory management
- Educational automation projects
- ATL STEM exhibitions

## Technologies Used

- Arduino UNO
- RFID Technology
- MFRC522 RFID Reader
- EEPROM Memory
- Embedded C/C++ Programming
- Electronic Indicators

## Repository Structure

```text
ATL-006-RFID-Based-Library-Management-System/
│
├── README.md
├── code/
│   └── rfid-library-management.ino
├── circuit-diagram/
│   └── rfid-library-management-circuit.png
├── components/
│   └── components.md
├── images/
├── documentation/
│   └── project-documentation.md
└── videos/
    └── video-details.md
```

## Advantages

- Reduces manual book issue and return recording in the demonstration.
- Provides quick RFID-based identification.
- Maintains book status electronically.
- Retains stored status using EEPROM.
- Provides simple audio and visual feedback.
- Demonstrates practical library automation.

## Limitations

- Each book must have a registered RFID tag.
- The system identifies registered tags but does not independently identify the person borrowing a book.
- The system has limited storage capacity.
- RFID reading depends on tag compatibility and scanning distance.
- The prototype does not provide a complete library database or network-based management system.

## Future Improvements

- Add an OLED display to show book status and details.
- Add a keypad for librarian access.
- Add student RFID cards for borrower identification.
- Add Bluetooth or Wi-Fi connectivity.
- Develop a computer-based library database.
- Generate digital issue and return reports.

## Conclusion

The RFID-Based Library Management System demonstrates how RFID technology and a microcontroller can be used to automate basic library book issue and return operations.

The project provides practical learning in RFID communication, embedded programming, EEPROM storage, and electronic automation.

**Developed for:** Atal Tinkering Lab (ATL) – STEM Learning and Innovation

**Project ID:** ATL-006