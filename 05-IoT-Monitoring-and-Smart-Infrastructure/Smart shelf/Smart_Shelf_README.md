# Smart Shelf Using Arduino UNO, Ultrasonic Sensor and OLED Display

## Project Overview

The Smart Shelf is a simple inventory-monitoring prototype. An
ultrasonic sensor measures the distance between the sensor and the
surface of an item (or the top of a stack) on the shelf. Arduino UNO
compares the measured distance with a calibrated threshold and displays
the shelf status on an OLED screen.

This basic version indicates whether the monitored shelf area is
**OCCUPIED** or **AVAILABLE**. It does not identify individual products
or count items.

## Objectives

-   Monitor whether a designated shelf area is occupied.
-   Measure distance using an ultrasonic sensor.
-   Process readings with Arduino UNO.
-   Display distance and shelf status on an OLED screen.
-   Demonstrate a basic smart inventory-monitoring concept.

## Working Principle

1.  The ultrasonic sensor sends a short sound pulse.
2.  The pulse reflects from the nearest object and returns to the
    sensor.
3.  Arduino calculates distance from the echo time.
4.  The measured distance is compared with a threshold established
    during calibration.
5.  The OLED displays the distance and an OCCUPIED or AVAILABLE status.

## Components

-   Arduino UNO --- 1
-   HC-SR04 ultrasonic sensor --- 1
-   0.96-inch I2C OLED display (SSD1306, 128×64) --- 1
-   Breadboard --- 1
-   Jumper wires --- as required
-   USB cable / regulated 5V supply --- 1
-   Shelf prototype and mounting brackets --- 1 set
-   Optional push button for resetting or changing the threshold --- 1

## Circuit Connections

### HC-SR04 to Arduino UNO

  HC-SR04 pin   Arduino UNO
  ------------- -------------
  VCC           5V
  GND           GND
  TRIG          D9
  ECHO          D10

### I2C OLED to Arduino UNO

  -----------------------------------------------------------------------
  OLED pin                            Arduino UNO
  ----------------------------------- -----------------------------------
  VCC                                 According to display module rating
                                      (many breakout boards support 5V;
                                      verify yours)

  GND                                 GND

  SDA                                 A4

  SCL                                 A5
  -----------------------------------------------------------------------

The HC-SR04 echo output is 5V and is suitable for the 5V UNO input. If
using a 3.3V-only controller instead, level shifting is required. Check
the OLED board's voltage and I2C address (commonly 0x3C or 0x3D).

## Software Requirements

-   Arduino IDE
-   Adafruit GFX library
-   Adafruit SSD1306 library
-   Wire library (included with Arduino IDE)

## Calibration

Mount the sensor so it faces the shelf area to be monitored. Measure the
distance when the shelf area is empty and when an item is present.
Choose a threshold between those measurements. The exact threshold
depends on the shelf geometry and sensor placement.

## Limitations

-   The basic design monitors one sensing zone only.
-   It detects the nearest reflecting surface, not product identity.
-   Irregular, soft, angled or sound-absorbing surfaces can affect
    readings.
-   Multiple objects or shelf sections require additional sensors and
    logic.
-   This prototype does not automatically update an online inventory
    database.

## Safety and Reliability

Secure the sensor and display so they cannot fall. Keep wiring insulated
and away from moving parts. Use a suitable regulated supply. Avoid
placing the electronics where items can strike or crush them.

## Possible Improvements

-   Add multiple ultrasonic sensors to monitor several shelf sections.
-   Add a buzzer or LED for low-stock alerts.
-   Add buttons to configure the distance threshold.
-   Add Wi-Fi or GSM connectivity for remote inventory updates.
-   Add barcode/RFID scanning if product identification is required.
