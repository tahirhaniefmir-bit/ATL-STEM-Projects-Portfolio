# Wildlife Motion-Triggered Camera System

## 1. Project Overview

The Wildlife Motion-Triggered Camera System uses an Arduino Uno and a motion sensor to detect movement near a camera. When movement is detected, the camera captures a photograph and saves the image to a microSD card through an SD card module.

The system can be installed near a wildlife observation area to record animal activity without requiring a person to operate the camera continuously.

> **Hardware assumption:** This documentation is based on an **ArduCAM Mini 2MP Plus (OV2640, SPI version)** camera module. A basic OV7670 camera or an ordinary parallel-interface camera is not a direct replacement. Check that the exact camera module is compatible with the Arduino Uno and its library before purchasing or wiring it.

## 2. Objectives

- Detect movement using a PIR motion sensor.
- Trigger the camera automatically when motion is detected.
- Capture photographs of wildlife.
- Save captured image files to a microSD card.
- Reduce the need for continuous manual monitoring.
- Provide a low-cost prototype for wildlife observation.

## 3. Components Required

| No. | Component | Quantity |
|---:|---|---:|
| 1 | Arduino Uno | 1 |
| 2 | ArduCAM Mini 2MP Plus (OV2640, SPI version) | 1 |
| 3 | PIR motion sensor (HC-SR501 or compatible) | 1 |
| 4 | MicroSD card module (SPI, 3.3V-compatible) | 1 |
| 5 | microSD card (FAT32, capacity supported by the module) | 1 |
| 6 | Jumper wires | As required |
| 7 | Breadboard or prototyping PCB | 1 |
| 8 | Regulated power supply suitable for all modules | 1 |
| 9 | Weather-resistant enclosure | 1 |
| 10 | Camera mounting bracket | 1 |

## 4. Circuit Connections

The Arduino Uno uses its hardware SPI pins for both the ArduCAM and the SD card module. The devices share the SPI data and clock lines, but each device must have its own chip-select (CS) pin.

### Arduino Uno pin connections

| Module | Module pin | Arduino Uno |
|---|---|---|
| PIR sensor | VCC | Supply voltage specified for the sensor (HC-SR501 is commonly powered from 5V) |
| PIR sensor | OUT | D2 |
| PIR sensor | GND | GND |
| ArduCAM Mini | SCK | D13 |
| ArduCAM Mini | MISO | D12 |
| ArduCAM Mini | MOSI | D11 |
| ArduCAM Mini | CS | D10 |
| ArduCAM Mini | VCC | Only the voltage specified by the exact ArduCAM board |
| ArduCAM Mini | GND | GND |
| SD card module | SCK | D13 |
| SD card module | MISO | D12 |
| SD card module | MOSI | D11 |
| SD card module | CS | D4 |
| SD card module | VCC | As specified for the exact SD module |
| SD card module | GND | GND |

**Important wiring notes**

- D10 and D4 are separate chip-select pins in this example. The software must set the inactive device's CS pin HIGH before communicating with the other SPI device.
- All modules must share a common GND.
- Do not assume every camera or SD breakout accepts 5V logic or 5V power. Some boards include regulators and level shifters; others do not. Follow the exact board manufacturer's voltage and logic-level requirements.
- Keep SPI wires short and secure. Unreliable wiring can cause failed image captures or SD writes.
- The Arduino Uno's onboard LED is not used as a camera flash.

## 5. Working Principle

1. The PIR sensor monitors the area for changes in infrared radiation caused by a moving warm object.
2. When an animal moves within the sensor's detection area, the PIR output changes to HIGH.
3. The Arduino detects this signal on digital pin D2.
4. The Arduino communicates with the ArduCAM module over SPI and requests a photograph.
5. The captured image data is transferred to the microSD card.
6. The image is saved as a file on the card, using a unique filename to avoid overwriting earlier photographs.
7. The system waits for a short cooldown period before accepting another trigger. This helps prevent many duplicate photographs from one continuous movement event.

## 6. Software Requirements

- Arduino IDE
- ArduCAM library compatible with the exact ArduCAM Mini 2MP Plus board
- SPI library (included with the Arduino environment)
- SD library or the storage support specified by the ArduCAM example for the selected hardware

Use the example sketch supplied for the **ArduCAM Mini 2MP Plus with an Arduino Uno and SD storage** as the starting point. Add PIR-trigger handling to that working camera-and-storage example. Library examples and pin definitions can differ between ArduCAM board revisions, so verify them against the module documentation.

## 7. Suggested Program Logic

The program should:

1. Configure D2 as the PIR input.
2. Initialize SPI, the camera, and the SD card.
3. Check that the camera and SD card initialize successfully.
4. Continuously read the PIR sensor output.
5. When motion is detected and the cooldown period has elapsed, capture an image.
6. Create a new filename for the photograph.
7. Write the complete image data to the microSD card and close the file.
8. Return to monitoring for the next motion event.

## 8. Photograph Storage

Photographs are stored on the microSD card. A simple filename sequence could look like:

```text
PHOTO0001.JPG
PHOTO0002.JPG
PHOTO0003.JPG
PHOTO0004.JPG
```

The actual file format, image size, filename rules, and maximum card capacity depend on the camera library and SD implementation. Format the card as FAT16/FAT32 as required by the library and module. Always close the file after writing and safely power down before removing the card.

## 9. Testing Procedure

1. Check every connection and confirm the voltage requirements of each module.
2. Upload the camera-and-SD example and verify that it can save a test photograph.
3. Connect the PIR output to D2 and upload the motion-triggered version of the program.
4. Allow the PIR sensor to stabilize after power-up; the required time depends on the sensor.
5. Move through the sensor's detection area.
6. Remove the microSD card only after the system has finished writing and power is off.
7. Open the card on a computer and check that the photograph was saved and can be viewed.
8. Adjust the PIR sensitivity, detection range, and cooldown time to suit the installation.

## 10. Applications

- Wildlife observation and research prototypes
- Monitoring animal movement near feeding or watering locations
- Nature study and educational projects
- Recording activity on trails or in gardens
- Remote observation of areas where continuous human presence is difficult

## 11. Limitations and Safety

- A PIR sensor detects changes in infrared radiation; it does not identify animals. Sun-heated objects, people, and other warm moving objects may also trigger the camera.
- Detection range and reliability depend on the PIR sensor, mounting height, orientation, weather, and surrounding environment.
- The Arduino Uno has limited RAM. Use a camera module and capture method specifically supported by the Uno; high-resolution image buffering may exceed its memory.
- A camera that uses a parallel data bus may require more pins and memory than the Uno can comfortably provide. Do not substitute an OV7670 module without a suitable interface and a verified implementation.
- Camera and SD card modules can have different voltage and logic-level requirements. Incorrect power or logic levels can permanently damage them.
- Outdoor installations need a weather-resistant enclosure, protected wiring, and a suitable power source. Keep the camera lens and PIR sensor unobstructed.
- Use the system responsibly, respect privacy, and follow local wildlife and protected-area rules. Do not disturb, bait, trap, or approach wildlife to obtain photographs.

## 12. Future Improvements

- Add a real-time clock (RTC) to record the date and time of each photograph.
- Add a low-power sleep mode to reduce battery consumption.
- Add an infrared illumination system for night photography, if supported by the camera and designed safely.
- Add battery-voltage monitoring.
- Use a weatherproof enclosure and improved mounting system.
- Add image review or wireless transfer using a separate compatible communication module.

## 13. Conclusion

The Wildlife Motion-Triggered Camera System is an Arduino-based prototype that detects movement with a PIR sensor, triggers an SPI camera, and stores photographs on a microSD card. It demonstrates automatic image capture and local storage for wildlife observation. Reliable operation depends on using a camera module compatible with the Arduino Uno, correct SPI wiring, suitable power, and verified camera/SD software.
