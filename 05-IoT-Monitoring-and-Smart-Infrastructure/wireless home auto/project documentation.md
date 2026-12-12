# PROJECT DOCUMENTATION
# WIRELESS HOME AUTOMATION SYSTEM

## 1. Introduction

Home automation refers to the use of electronic devices and communication technologies to control household appliances automatically or remotely.

This project demonstrates a basic wireless home automation system using Arduino UNO and Bluetooth technology. It allows users to control a bulb using commands sent from a smartphone.

## 2. Problem Statement

Traditional electrical switches require users to operate appliances manually. This project provides a simple wireless alternative that allows users to control a connected electrical appliance remotely within Bluetooth communication range.

## 3. Aim

To design and develop a wireless home automation prototype using Arduino UNO, a Bluetooth module, and a relay module.

## 4. Objectives

- Understand wireless communication using Bluetooth.
- Interface a Bluetooth module with Arduino UNO.
- Control an electrical load using a relay.
- Develop a smartphone-based appliance control system.
- Apply programming and electronics concepts to a real-world problem.

## 5. Components Used

1. Arduino UNO
2. HC-05 Bluetooth module
3. 5V single-channel relay module
4. Bulb and suitable holder
5. Breadboard
6. Jumper wires
7. Power supply

## 6. System Architecture

Smartphone
    |
    | Bluetooth Communication
    |
HC-05 Bluetooth Module
    |
    | Serial Data
    |
Arduino UNO
    |
    | Digital Output
    |
Relay Module
    |
    |
Bulb (Electrical Load)

## 7. Working Methodology

The system operates through wireless serial communication.

Step 1: The Bluetooth module is powered and paired with a smartphone.

Step 2: The user opens a Bluetooth terminal application.

Step 3: The user sends a predefined command, such as '1' to switch ON the bulb or '0' to switch it OFF.

Step 4: The Bluetooth module transmits the received command to Arduino UNO.

Step 5: Arduino checks the incoming character and controls the relay accordingly.

Step 6: The relay switches the connected bulb ON or OFF.

## 8. Suggested Arduino Pin Connections

### Bluetooth Module (HC-05)

- VCC → 5V
- GND → GND
- TXD → Arduino D10
- RXD → Arduino D11 through a suitable voltage divider

### Relay Module

- VCC → 5V
- GND → GND
- IN → Arduino D7

### Bulb

- Connected to the relay's COM and NO terminals through an appropriately rated, safely enclosed circuit.

Note: The HC-05 RXD input is not 5V tolerant. Use a voltage divider on Arduino TX to HC-05 RXD.

## 9. Software Implementation

The Arduino program uses the SoftwareSerial library to communicate with the Bluetooth module.

The program continuously checks incoming Bluetooth data.

- Command '1': Turns ON the relay.
- Command '0': Turns OFF the relay.

The relay module may be active-LOW or active-HIGH. The code must match the actual relay module.

## 10. Advantages

- Wireless appliance control.
- Simple and affordable design.
- Easy to understand and implement.
- Practical demonstration of embedded systems.
- Supports hands-on STEM learning.

## 11. Limitations

- Bluetooth communication has limited range.
- The system requires Bluetooth pairing.
- Basic implementation controls only one appliance.
- It does not provide internet-based remote access.

## 12. Applications

- Smart home lighting.
- Wireless electrical appliance control.
- Smart classroom demonstrations.
- Assistive technology.
- Educational robotics and IoT projects.

## 13. Future Scope

The project can be upgraded by adding:
- Multiple relay channels.
- Voice-controlled switching.
- Wi-Fi connectivity.
- Mobile application interface.
- Automatic lighting using motion sensors.
- Energy monitoring sensors.

## 14. Safety Considerations

Electrical safety is essential when working with relay modules and household appliances.

For school demonstrations, use a low-voltage DC bulb wherever possible. Any mains AC connection must be properly enclosed, insulated, fused, and installed by a qualified electrician. Never handle exposed live wiring.

## 15. Conclusion

The Wireless Home Automation System successfully demonstrates how Bluetooth communication and microcontroller technology can be combined to control electrical appliances wirelessly.

The project provides practical knowledge of Arduino programming, serial communication, relay interfacing, and smart home technology.

## 16. Project Information

Project Name: Wireless Home Automation System

Project Category: Electronics / IoT

Microcontroller: Arduino UNO

Communication: Bluetooth

Developed and Documented by: Er. Tahir


*Innovate, Experiment, Create.*