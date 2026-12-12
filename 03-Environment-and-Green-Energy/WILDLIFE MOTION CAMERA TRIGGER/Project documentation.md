# Wildlife Motion-Triggered Camera System

## 1. Introduction

The Wildlife Motion-Triggered Camera System is an automatic wildlife monitoring project based on Arduino Uno. It uses a PIR motion sensor to detect movement and an ArduCAM camera module to capture photographs automatically.

When an animal moves in front of the PIR sensor, the Arduino triggers the camera. The captured photograph is saved to a microSD card through an SD card module. This allows wildlife photographs to be collected without manually operating the camera.

## 2. Objectives

- Detect animal movement using a PIR motion sensor.
- Automatically trigger the camera when movement is detected.
- Capture photographs of wildlife.
- Save photographs on a microSD card.
- Reduce the need for continuous human monitoring.
- Develop a low-cost wildlife observation system.

## 3. Components Required

1. Arduino Uno
2. ArduCAM Mini 2MP Plus (OV2640 SPI camera)
3. PIR Motion Sensor (HC-SR501)
4. MicroSD Card Module
5. MicroSD Card
6. Jumper Wires
7. Breadboard or PCB
8. Regulated Power Supply
9. Weather-resistant Enclosure
10. Camera Mounting Bracket

## 4. Working Principle

1. The PIR sensor continuously monitors the surrounding area.
2. When an animal moves within its detection range, the sensor sends a HIGH signal to the Arduino.
3. The Arduino receives the motion signal.
4. The Arduino activates the ArduCAM camera module.
5. The camera captures a photograph in JPEG format.
6. The photograph is transferred to the microSD card.
7. The image is saved with a unique filename.
8. The system returns to monitoring for the next movement.

## 5. Circuit Connections

- PIR sensor OUT → Arduino D2
- Camera CS → Arduino D7
- SD card CS → Arduino D9
- Camera SCK → Arduino D13
- Camera MISO → Arduino D12
- Camera MOSI → Arduino D11
- SD card SCK → Arduino D13
- SD card MISO → Arduino D12
- SD card MOSI → Arduino D11
- All GND pins → Common GND

The camera and SD card share the SPI communication pins but use separate chip-select pins.

## 6. Software Requirements

- Arduino IDE
- ArduCAM library
- SPI library
- SD library
- Wire library

The ArduCAM library must be configured for the OV2640 Mini 2MP Plus camera in its memorysaver.h file.

## 7. Applications

- Wildlife observation
- Animal movement monitoring
- Forest research
- Nature photography
- Monitoring animal activity near water sources
- Educational and research projects

## 8. Future Improvements

- Add a real-time clock to record photograph dates and times.
- Add battery power for remote operation.
- Add infrared illumination for night photography.
- Add wireless image transfer.
- Add a weatherproof enclosure.
- Add a low-power sleep mode.

## 9. Conclusion

The Wildlife Motion-Triggered Camera System is an automatic wildlife monitoring prototype. It uses a PIR sensor to detect movement, an ArduCAM camera to capture photographs, and a microSD card to store the captured images. The project demonstrates how Arduino can be used for automatic wildlife observation and image recording.