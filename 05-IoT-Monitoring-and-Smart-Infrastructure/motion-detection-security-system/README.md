# SMART MOTION DETECTION SECURITY SYSTEM

**Project by:** ER. TAHIR INSIGHTS\
**Platform:** Arduino UNO\
**Project type:** PIR-based motion detection and alert system

## 1. Project Overview

The Smart Motion Detection Security System uses a Passive Infrared (PIR)
sensor to detect movement in its field of view. When motion is detected,
the Arduino UNO activates a relay module, buzzer, and LED. When no
motion is detected, these outputs are switched off.

The relay can be used to control a separate device or alarm circuit,
provided the relay contacts and wiring are suitable for that load.

## 2. Objectives

-   Detect human or animal movement using a PIR sensor.
-   Trigger an audible alert using a buzzer.
-   Provide a visual alert using an LED.
-   Switch an external circuit through a relay module.
-   Display system status through the Arduino Serial Monitor.

## 3. Components Required

  ---------------------------------------------------------------------------
                   No. Component                     Quantity Purpose
  -------------------- ----------------- -------------------- ---------------
                     1 Arduino UNO                          1 Main controller

                     2 PIR motion sensor                    1 Detects
                       (e.g. HC-SR501)                        movement

                     3 5V relay module,                     1 Switches an
                       preferably with                        external
                       driver and                             circuit
                       protection                             

                     4 5V active buzzer                     1 Audible alert
                       module                                 

                     5 LED                                  1 Visual alert

                     6 220 Ω resistor                       1 Limits LED
                                                              current

                     7 Breadboard                           1 Prototyping

                     8 Jumper wires               As required Connections

                     9 USB cable /                          1 Powers the
                       suitable 5V                            Arduino
                       supply                                 

                    10 External load and          As required Optional device
                       suitable supply                        controlled by
                                                              relay
  ---------------------------------------------------------------------------

*Note: A bare buzzer or relay coil may require a suitable driver
circuit. Use modules designed for Arduino-level control where possible.*

## 4. Pin Connections

  Module / Component   Arduino UNO connection
  -------------------- -----------------------------------------
  PIR VCC              5V (check the sensor's rated supply)
  PIR GND              GND
  PIR OUT              Digital pin 9
  Relay module VCC     5V (check module requirements)
  Relay module GND     GND
  Relay module IN      Digital pin 10
  Buzzer signal / +    Digital pin 2 (for a compatible module)
  Buzzer GND / −       GND
  LED anode (+)        Digital pin 7 through a 220 Ω resistor
  LED cathode (−)      GND

All low-voltage modules should share a common GND with the Arduino
unless the module's design specifies otherwise. Verify the pin labels
and voltage requirements printed on each module before connecting it.

## 5. Working Principle

1.  When powered on, the Arduino configures the sensor and output pins.
2.  The relay, buzzer, and LED are initially switched off.
3.  The program waits 30 seconds for the PIR sensor to stabilize.
4.  The Arduino continuously reads the PIR sensor output.
5.  If the PIR output is HIGH, motion is detected:
    -   Relay is activated.
    -   Buzzer is switched on.
    -   LED is switched on.
    -   A warning message is printed in the Serial Monitor.
6.  If the PIR output is LOW, the system treats the area as having no
    detected motion:
    -   Relay is deactivated.
    -   Buzzer is switched off.
    -   LED is switched off.
    -   A safe-status message is printed.

The loop checks the sensor approximately every 200 milliseconds, in
addition to the time required to execute the code and print serial
messages.

## 6. Relay Logic

This sketch assumes an **active-LOW relay module**:

-   `LOW` = relay ON
-   `HIGH` = relay OFF

If your relay module is active HIGH, change the definitions to:

``` cpp
const int RELAY_ON = HIGH;
const int RELAY_OFF = LOW;
```

Confirm the relay module's trigger logic before connecting a load.

## 7. Software Requirements

-   Arduino IDE
-   Arduino UNO board support
-   USB data cable
-   No external Arduino libraries are required for this sketch.

## 8. Upload and Testing Procedure

1.  Assemble the circuit with the power disconnected.
2.  Check every connection against the pin table and module labels.
3.  Connect the Arduino UNO to the computer using a USB data cable.
4.  Open Arduino IDE and paste the project sketch.
5.  Select **Tools → Board → Arduino UNO**.
6.  Select the correct port under **Tools → Port**.
7.  Click **Verify** and then **Upload**.
8.  Open **Tools → Serial Monitor** and set the baud rate to **9600**.
9.  Allow the PIR sensor to stabilize for approximately 30 seconds after
    startup.
10. Move in front of the sensor and check that the relay, buzzer, and
    LED activate.
11. Stop moving and observe the sensor output and outputs. PIR modules
    may remain HIGH for a short period depending on their delay and
    sensitivity settings.

## 9. Program Configuration

  Setting                           Value
  --------------------------------- ------------
  PIR input pin                     D9
  Relay control pin                 D10
  Buzzer control pin                D2
  LED control pin                   D7
  Serial baud rate                  9600
  PIR startup stabilization delay   30,000 ms
  Main loop delay                   200 ms
  Relay trigger assumption          Active LOW

## 10. Important Safety Notes

-   Do not connect mains AC directly to a breadboard or Arduino.
-   If switching a mains-powered appliance, use a properly rated,
    enclosed relay assembly, insulated terminals, strain relief, fusing
    where appropriate, and safe clearances. Mains wiring should be
    completed and checked by a qualified person.
-   The relay module's contact rating must be suitable for the load,
    including motor or inductive-load inrush current.
-   Do not power a relay coil or other high-current load directly from
    an Arduino I/O pin.
-   Check the operating voltage and output compatibility of the PIR
    sensor, relay module, and buzzer before wiring.
-   Disconnect power before changing circuit connections.

## 11. Limitations

-   A PIR sensor detects changes in infrared radiation; it does not
    identify a person or distinguish people from animals.
-   Detection range and sensitivity depend on the sensor, its placement,
    and the environment.
-   The sketch turns outputs off as soon as the PIR output returns LOW.
    It does not implement a latched alarm, event logging, Wi-Fi
    notification, or password-based disarming.
-   False triggers may occur due to environmental changes or unsuitable
    sensor placement.

## 12. Possible Future Improvements

-   Add an adjustable alarm duration or alarm latch.
-   Add an LCD/OLED to show system status.
-   Add GSM, Wi-Fi, or IoT notifications.
-   Add a keypad or RFID-based arming/disarming feature.
-   Add battery backup and power-failure indication.
-   Add event logging with a real-time clock and memory card.

## 13. Source Code

The Arduino sketch supplied for this project should be saved as:

`Smart_Motion_Detection_Security_System.ino`

The README documents the supplied sketch and its stated pin assignments.
Keep the `.ino` file in the same project folder as this `README.md`
file.

------------------------------------------------------------------------

**Project:** Smart Motion Detection Security System\
**Attribution:** ER. TAHIR INSIGHTS
