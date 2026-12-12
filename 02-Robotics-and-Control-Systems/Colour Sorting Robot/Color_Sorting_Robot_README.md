# Color Sorting Robot

## Project Overview

The Color Sorting Robot detects the colour of an object and directs it
into a matching collection area. This reference design uses an Arduino
UNO, a TCS3200/TCS230 colour sensor and a servo-operated sorting gate.
Objects are presented one at a time beneath the sensor.

## Objectives

-   Detect selected object colours.
-   Process sensor readings using Arduino UNO.
-   Sort objects into separate collection bins.
-   Demonstrate sensing, automation and actuator control.

## Working Principle

1.  Place one object in the sensing position under consistent lighting.
2.  The TCS3200 measures reflected red, green and blue light components.
3.  Arduino compares sensor readings with calibrated colour ranges.
4.  A servo moves the sorting gate toward the matching bin.
5.  The object enters the selected bin and the gate returns to its
    starting position.

## Reference Design

This is a single-object servo-gate sorter. A conveyor belt is not
included in the basic design.

## Component List

-   Arduino UNO --- 1
-   TCS3200/TCS230 colour sensor module --- 1
-   Servo motor (e.g. SG90 for a lightweight gate) --- 1
-   Breadboard or prototyping board --- 1
-   Jumper wires --- as required
-   Regulated 5 V supply suitable for the servo --- 1
-   USB cable --- 1
-   Sorting chute and gate --- 1 set
-   Collection bins --- 3 or more
-   Assorted test objects --- several

## Connections (typical TCS3200 module)

  TCS3200 pin   Arduino UNO
  ------------- -----------------------------------
  VCC           5V, if supported by the module
  GND           GND
  S0            D2
  S1            D3
  S2            D4
  S3            D5
  OUT           D6
  OE            GND, if active-low OE is provided

Servo signal connects to D9. Power the servo from a separate regulated
supply sized for its current. Connect the external supply ground to
Arduino GND. Do not power a loaded servo from the UNO 5 V pin. Check the
exact module and servo specifications.

## Software

-   Arduino IDE
-   Arduino Servo library (included with the IDE)

## Calibration and Testing

-   Keep sensor distance and lighting consistent.
-   Record readings for several samples of each target colour.
-   Set thresholds using the readings from your actual sensor and
    objects.
-   Test servo positions so each gate position aligns with its
    collection bin.
-   Test one object at a time before increasing the operating rate.

## Limitations

-   Readings vary with lighting, distance, surface texture and material.
-   Similar shades may be misclassified without careful calibration.
-   Transparent, glossy or very dark objects may be difficult to detect.
-   This basic design sorts one object at a time and has no conveyor.

## Safety

Keep fingers clear of moving linkages. Secure the sensor, servo and
chute. Disconnect power before changing wiring. Use a suitable regulated
supply and avoid short circuits.

## Possible Improvements

-   Add a conveyor belt, DC motor and suitable motor driver.
-   Add an IR sensor to detect object arrival.
-   Add an LCD/OLED to display the detected colour and count.
-   Add more collection bins and a reject bin for unknown colours.

------------------------------------------------------------------------

**Project Developer:** Er Tahir\
**Documented by:** Er Tahir
