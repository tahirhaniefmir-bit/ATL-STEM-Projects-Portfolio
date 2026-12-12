# About the Project: Automatic Toilet Flusher

## Introduction
The Automatic Toilet Flusher is an Arduino Uno-based automation prototype. An IR sensor monitors the user area, and a servo motor operates an existing toilet flush button or lever after the user leaves.

## Aim
To create a touch-free prototype that detects a toilet-use cycle and activates the flush mechanism after the area becomes vacant.

## Objectives
- Detect a seated user with an IR sensor.
- Recognize when the user leaves the sensor's detection area.
- Use a vacancy-confirmation delay to reduce false triggering.
- Control a servo motor with an Arduino Uno.
- Trigger the existing flush mechanism once per occupancy cycle.

## Hardware
1. **Arduino Uno:** Reads the sensor and controls the servo.
2. **IR sensor module:** Detects a person in its field of view. Its range and output polarity must be tested.
3. **Servo motor:** Moves a linkage to operate the flush button or handle.
4. **External regulated 5 V supply:** Supplies the servo's current.
5. **Mounting hardware and wires:** Secure and connect the prototype.

## Methodology
The Arduino continuously reads the IR sensor. When a person is detected, it records an occupied state. When detection stops, a timer starts. If the sensor continues to report an empty area for the configured delay, the Arduino moves the servo to its flush position, holds briefly, and returns it to the rest position. The system then waits for a new occupancy event before another automatic flush.

## Applications
- Touch-free toilet-flushing demonstrations.
- Educational projects involving sensors, microcontrollers, and actuators.
- Prototype automation for compatible existing flush mechanisms.

## Advantages
- Reduces the need to touch a shared flush handle.
- Demonstrates practical sensor-based automation.
- Uses commonly available electronic components.
- Can be adapted to different flush buttons or levers with suitable mechanical mounting.

## Limitations
A basic IR obstacle sensor can be affected by distance, angle, sunlight, reflective surfaces, and clothing. It is not a certified occupancy or safety sensor. A single sensor may falsely indicate that the area is empty, so thorough testing and a manual flush option are important. The servo only operates the existing flush mechanism; it does not directly clean or disinfect the commode.

## Safety Precautions
- Keep electronics protected from water and condensation.
- Use a regulated, correctly rated low-voltage servo supply.
- Do not power a loaded servo from the Arduino Uno 5 V pin.
- Connect external servo supply GND to Arduino GND.
- Use a secure linkage and do not force the plumbing mechanism.
- Keep mains voltage away from wet areas and follow local electrical requirements.

## Conclusion
The project demonstrates how an IR sensor, Arduino Uno, and servo motor can automate a flush after a user leaves. Reliability depends on sensor placement, vacancy timing, suitable servo torque, and safe mechanical installation.
