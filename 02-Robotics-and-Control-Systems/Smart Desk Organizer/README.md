SMART DESK ORGANISER

An RFID-Based Automatic Two-Compartment Organising System

Project ID: ATL-003
Category: Arduino and Electronics
Controller: Arduino UNO

1. Project Overview

The Smart Desk Organiser is an Arduino-based project designed to provide organised and controlled storage using RFID technology. It consists of two separate compartments, each operated by an independent servo motor.

When an authorised RFID card is scanned, the Arduino identifies the card and activates the corresponding servo motor to open the assigned compartment. The OLED display provides information about the access status.

2. Objectives

- Develop an automated desk organiser.
- Use RFID authentication for compartment access.
- Control two compartments independently.
- Display access information on an OLED screen.
- Demonstrate the applications of embedded systems and automation.

3. Hardware Components

- Arduino UNO
- 2 Servo Motors
- RC522 RFID Reader Module
- RFID Cards/Tags
- OLED Display (I2C)
- Desk Organiser Body
- Jumper Wires
- External 5V power supply for servo motors

4. Working Principle

1. The Arduino UNO initializes the RFID reader and OLED display.
2. The user scans an RFID card.
3. Arduino checks the scanned card's registered UID.
4. If the card is authorised for Compartment 1, Servo 1 opens it.
5. If the card is authorised for Compartment 2, Servo 2 opens it.
6. The OLED displays the access status.
7. The servo returns the compartment to its closed position after the programmed delay.

Unauthorised cards are rejected and an access-denied message is displayed.

5. Applications

- Smart desk storage
- Stationery organisation
- Secure storage of small accessories
- Smart lockers and storage systems
- Educational demonstrations of RFID and automation

6. Future Scope

- Add a password-based access system.
- Add a buzzer for unauthorised access alerts.
- Add more compartments.
- Add Bluetooth or Wi-Fi monitoring.
- Maintain an access history.

7. Project Files

- Arduino Code: "code/smart-desk-organiser.ino"
- Circuit Diagram: "circuit-diagram/smart-desk-organiser-circuit.png"
- Components List: "components/components.txt"
- Detailed Documentation: "documentation/project-documentation.md"
- Video Details: "videos/video-details.md"

8. Conclusion

The Smart Desk Organiser demonstrates how RFID technology, microcontrollers, servo motors and OLED displays can be integrated to develop an automated storage system. It provides students with practical knowledge of electronics, programming and automation.