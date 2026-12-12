# Smart Refrigerator Alert System

## 1. Project Overview
The Smart Refrigerator Alert System uses an Arduino Uno, a magnetic reed switch, a magnet, and a buzzer to alert the user when the refrigerator door is left open.

The reed switch is mounted on the refrigerator frame and the magnet is mounted on the door. When the door closes, the magnet comes close to the reed switch and changes its contact state. When the door opens, the magnet moves away. The Arduino detects this change and activates the buzzer if the door remains open longer than the set delay.

## 2. Objectives
- Detect whether the refrigerator door is open or closed.
- Warn the user if the door remains open for too long.
- Reduce unnecessary cooling loss and help avoid food spoilage caused by an accidentally open door.
- Demonstrate a simple Arduino-based automation system.

## 3. Components Required

| No. | Component | Quantity |
|---:|---|---:|
| 1 | Arduino Uno | 1 |
| 2 | Magnetic reed switch (normally-open contact type) | 1 |
| 3 | Small permanent magnet | 1 |
| 4 | Active buzzer (5 V) | 1 |
| 5 | Jumper wires | As required |
| 6 | USB cable or suitable regulated 5 V supply | 1 |

## 4. Circuit Connections

### Magnetic reed switch
- One reed-switch terminal → Arduino D2
- Other reed-switch terminal → Arduino GND
- The sketch uses the Arduino's internal pull-up resistor (`INPUT_PULLUP`).

### Buzzer
- Buzzer positive (+) → Arduino D8
- Buzzer negative (-) → Arduino GND

Use a low-current 5 V active buzzer. If your buzzer draws more current than an Arduino pin can safely supply, drive it through a suitable transistor driver instead.

## 5. Working Principle
1. The magnet is fixed to the refrigerator door, aligned with the reed switch on the frame.
2. When the door is closed, the magnet is close to the switch. For the normally-open reed contact assumed here, the contact closes and D2 reads LOW.
3. When the door opens, the magnet moves away, the contact opens and D2 reads HIGH.
4. The Arduino starts an open-door timer.
5. If the door remains open for 10 seconds (the default delay), the buzzer sounds.
6. When the door closes, the buzzer turns off and the timer resets.

## 6. Arduino Program
The Arduino sketch is provided separately as `Smart_Refrigerator_Alert_System.ino` if supplied with this project package.

## 7. Calibration and Customization
Change `ALERT_DELAY_MS` in the sketch to adjust how long the door may remain open before the buzzer sounds. For example, `5000UL` means 5 seconds and `15000UL` means 15 seconds.

## 8. Important Notes
- This documentation assumes a **normally-open bare reed switch**: magnet near = contact closed. Reed switches and modules can have different contact arrangements. Test the switch with a continuity meter before wiring.
- If your switch reads HIGH with the door closed and LOW with it open, invert the `DOOR_OPEN` logic in the sketch.
- Keep the Arduino and wiring away from moisture and condensation inside the refrigerator. Mount electronics externally or in a suitable protected enclosure.
- This is a door-open alert demonstration, not a temperature-monitoring or food-safety device.

## 9. Applications
- Refrigerator door-open warning
- Cabinet and storage-door monitoring
- Simple magnetic security alarms
- School and robotics exhibitions

## 10. Conclusion
The project demonstrates how an Arduino Uno can monitor a refrigerator door using a magnetic reed switch and provide an audible warning through a buzzer when the door is left open.
