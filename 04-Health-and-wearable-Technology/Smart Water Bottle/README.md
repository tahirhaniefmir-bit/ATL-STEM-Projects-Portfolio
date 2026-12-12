SMART WATER BOTTLE

An Arduino-Based Smart Hydration Reminder System

Project ID: ATL-002
Project Category: Arduino and Electronics
Project Type: STEM / ATL Innovation Project
Microcontroller: Arduino Nano

---

1. Project Overview

The Smart Water Bottle is an Arduino-based hydration reminder system designed to encourage people to drink water at regular intervals throughout the day.

The project uses an Arduino Nano, Real-Time Clock (RTC) module, buzzer and push button. The RTC module maintains the current time, while the Arduino Nano controls the programmed reminder schedule.

Whenever a scheduled reminder time is reached, the buzzer produces an audible beep to remind the user to drink water. After drinking water, the user presses the push button to acknowledge the reminder.

The Arduino Nano detects the button press, records the acknowledgement and waits for the next scheduled reminder.

This project demonstrates how embedded systems and timekeeping technology can be used to develop a simple, affordable and useful hydration reminder device.

2. Problem Statement

People sometimes forget to drink water regularly because of busy schedules, work, studies and other daily activities.

The Smart Water Bottle aims to address this problem by providing automatic reminders at programmed times, helping users develop a more regular water-drinking routine.

3. Objectives

The main objectives are:

- To develop a smart hydration reminder system using Arduino Nano.
- To remind users to drink water at scheduled intervals.
- To use an RTC module for accurate timekeeping.
- To generate audible reminders using a buzzer.
- To provide a push button for acknowledging water intake.
- To understand the integration of input and output devices with a microcontroller.
- To promote awareness about regular hydration.
- To encourage practical learning in electronics, programming and automation.

4. Hardware Components

S. No.| Component| Quantity
1| Arduino Nano| 1
2| RTC Module (DS3231 / DS1307)| 1
3| Buzzer| 1
4| Push Button| 1
5| Breadboard / PCB| 1
6| Jumper Wires| As required
7| USB Cable| 1
8| Power Supply| 1
9| Protective Enclosure| 1 (if used)

5. Software Requirements

- Arduino IDE.
- Wire Library for I²C communication.
- RTClib or another compatible RTC library.
- Arduino C/C++ programming.

6. Working Principle

The system operates through the following steps:

1. System Initialization: The Arduino Nano initializes the RTC module, buzzer and push button.
2. Timekeeping: The RTC module maintains the current time.
3. Time Monitoring: The Arduino continuously reads the time from the RTC module.
4. Reminder Activation: When the programmed reminder time arrives, the buzzer produces a beep.
5. Water Intake: The user drinks water after hearing the reminder.
6. Button Acknowledgement: The user presses the push button to confirm the reminder.
7. Reminder Completion: The Arduino detects the button press and marks the current reminder as acknowledged.
8. Next Reminder: The system waits for the next programmed reminder and repeats the process.

The reminder schedule can be configured using fixed intervals or specific clock timings.

Note: The push button confirms user acknowledgement. It does not directly measure the quantity of water consumed.

7. Role of Major Components

Arduino Nano: Acts as the main controller and executes the reminder program.

RTC Module: Maintains the current time and communicates with the Arduino Nano through I²C.

Buzzer: Produces an audible beep when a scheduled reminder is activated.

Push Button: Allows the user to acknowledge a reminder after drinking water.

Power Supply: Provides electrical power to the Arduino and connected components.

8. Applications

- Personal hydration reminders.
- Daily water-drinking routine management.
- Health and wellness awareness.
- Office and workplace reminders.
- Student hydration reminders.
- Educational STEM demonstrations.
- Time-based automation projects.

9. Advantages

- Simple and low-cost design.
- Provides automatic water-drinking reminders.
- Uses an RTC module for time-based operation.
- Easy to program and customize.
- Requires only a few electronic components.
- Demonstrates practical microcontroller applications.
- Can be developed into a portable smart bottle system.

10. Future Scope

The project can be further improved by adding:

- OLED display to show the current time and reminder status.
- Water-level sensor to monitor the water level.
- Bluetooth connectivity for smartphone communication.
- Mobile application for hydration tracking.
- Rechargeable battery system.
- Daily water-intake counter.
- Adjustable reminder intervals.
- Vibration motor for silent reminders.

These are possible future improvements and are not necessarily features of the current prototype.

11. Circuit Diagram

The circuit diagram is maintained in:

"circuit-diagram/smart-water-bottle-circuit.png"

It illustrates the connections between the Arduino Nano, RTC module, buzzer and push button.

12. Source Code

The Arduino source code is maintained in:

"code/smart-water-bottle.ino"

The program handles RTC communication, reminder scheduling, buzzer activation and push-button acknowledgement.

13. Project Demonstration Video

Video link: To be added after uploading the project demonstration.

Example Markdown format:

"[Watch Smart Water Bottle Demonstration](YOUR_YOUTUBE_VIDEO_LINK)"

14. Project Folder Structure

ATL-002-Smart-Water-Bottle/
│
├── README.md
│
├── code/
│   └── smart-water-bottle.ino
│
├── circuit-diagram/
│   └── smart-water-bottle-circuit.png
│
├── components/
│   └── components.txt
│
├── images/
│
├── documentation/
│   └── project-documentation.md
│
└── videos/
    └── video-links.md

15. Educational Outcomes

Students can develop practical knowledge of:

- Arduino programming.
- RTC module interfacing.
- I²C communication.
- Digital input and output.
- Push-button interfacing.
- Buzzer control.
- Time-based automation.
- Electronic circuit development.
- Problem-solving and design thinking.

16. Conclusion

The Smart Water Bottle is a simple and useful STEM project demonstrating how electronics and embedded programming can address an everyday problem.

By integrating Arduino Nano, an RTC module, a buzzer and a push button, the project provides scheduled hydration reminders and allows users to acknowledge each reminder.

It provides students with practical experience in microcontroller programming, timekeeping, electronic interfacing and automation.

---

Project ID: ATL-002
Project Name: Smart Water Bottle
Developed as: ATL / STEM Innovation Project