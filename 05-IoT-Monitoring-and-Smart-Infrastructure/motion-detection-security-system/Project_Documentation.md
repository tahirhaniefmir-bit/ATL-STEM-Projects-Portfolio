SMART MOTION DETECTION SECURITY SYSTEM Project Documentation

Project Name: Smart Motion Detection Security System Project By: ER.
TAHIR INSIGHTS Controller: Arduino UNO

1.  INTRODUCTION

The Smart Motion Detection Security System is an Arduino-based project
that detects movement using a Passive Infrared (PIR) sensor. The Arduino
UNO continuously reads the sensor output. When motion is detected, the
system activates a relay module, buzzer, and LED. When motion is no
longer detected and the PIR output returns LOW, the system switches
these outputs OFF.

2.  OBJECTIVES

-   Detect movement in a monitored area using a PIR sensor.
-   Generate an audible warning using a buzzer.
-   Provide a visual indication using an LED.
-   Control an external electrical circuit using a relay module.
-   Display system status through the Arduino Serial Monitor.
-   Demonstrate a basic, low-cost electronic security system.

3.  SYSTEM COMPONENTS

The system uses an Arduino UNO, PIR motion sensor, 5V relay module,
buzzer module, LED, current-limiting resistor, breadboard, jumper wires,
and a USB cable or suitable power supply. The detailed component list is
provided in the separate Component_List file.

4.  PIN CONFIGURATION AND CONNECTIONS

PIR sensor: - VCC: Arduino 5V (check the sensor’s rated supply
voltage). - GND: Arduino GND. - OUT: Arduino digital pin 9.

Relay module: - VCC: Arduino 5V, if supported by the module. - GND:
Arduino GND. - IN: Arduino digital pin 10.

Buzzer module: - Signal or positive input: Arduino digital pin 2, for a
compatible buzzer module. - GND or negative input: Arduino GND.

LED: - Anode (positive): Arduino digital pin 7 through a 220-ohm
resistor. - Cathode (negative): Arduino GND.

Use compatible low-voltage modules and check their pin labels and
electrical requirements before wiring. Modules connected to the Arduino
should share a common ground where required by their design.

5.  WORKING PRINCIPLE

The PIR sensor detects changes in infrared radiation within its
detection area. Its output signal is read by the Arduino UNO.

The operation is as follows:

1.  When the system is powered ON, the Arduino configures the PIR input
    and output pins.

2.  The relay, buzzer, and LED are initially switched OFF.

3.  The program waits for 30 seconds to allow the PIR sensor to
    stabilize.

4.  The Arduino reads the PIR sensor output on digital pin 9.

5.  If the sensor output is HIGH, the Arduino treats this as motion
    detected.

6.  The Arduino activates the relay, buzzer, and LED.

7.  If the sensor output is LOW, the Arduino switches OFF the relay,
    buzzer, and LED.

8.  The process repeats continuously.

9.  OUTPUT AND INDICATION

When motion is detected: - Relay: ON - Buzzer: ON - LED: ON - Serial
Monitor: WARNING! MOTION DETECTED!

When no motion is detected: - Relay: OFF - Buzzer: OFF - LED: OFF -
Serial Monitor: AREA SAFE - NO MOTION

7.  PROGRAM CONFIGURATION

-   PIR sensor input: Digital pin 9
-   Relay control: Digital pin 10
-   Buzzer control: Digital pin 2
-   LED control: Digital pin 7
-   Serial communication speed: 9600 baud
-   PIR stabilization delay: 30,000 milliseconds (30 seconds)
-   Main loop delay: 200 milliseconds
-   Relay logic assumed by the supplied sketch: Active LOW

IMPORTANT RELAY NOTE: The supplied program assumes an active-LOW relay
module, where LOW activates the relay and HIGH deactivates it. If the
relay module is active HIGH, change the definitions in the sketch to:
const int RELAY_ON = HIGH; const int RELAY_OFF = LOW; Always verify the
relay module’s trigger logic before connecting an external load.

8.  SOFTWARE REQUIREMENTS

-   Arduino IDE
-   Arduino UNO board selection in the Arduino IDE
-   USB data cable
-   No external Arduino libraries are required by the supplied sketch

9.  UPLOAD AND TESTING PROCEDURE

10. Assemble the circuit according to the connection details.

11. Check the polarity, supply voltage, and pin labels of all modules.

12. Connect the Arduino UNO to a computer using a USB data cable.

13. Open the Arduino IDE and load the supplied sketch.

14. Select Tools > Board > Arduino UNO.

15. Select the correct port under Tools > Port.

16. Verify the sketch and upload it to the Arduino UNO.

17. Open the Serial Monitor and set the baud rate to 9600.

18. Wait approximately 30 seconds for the PIR sensor to stabilize.

19. Move within the sensor’s detection area and observe the relay,
    buzzer, LED, and Serial Monitor.

20. Stop moving and observe the outputs when the PIR output returns LOW.

Note: PIR modules may keep their output HIGH for a period determined by
their delay and sensitivity settings. Therefore, the outputs may not
switch OFF immediately after movement stops.

10. APPLICATIONS

-   Home and office security
-   Laboratory and classroom monitoring
-   Warehouse and storage-area monitoring
-   Garage security
-   Restricted-area motion alerts
-   Basic building automation demonstrations

11. ADVANTAGES

-   Simple and economical design
-   Easy to assemble and program
-   Provides both audible and visual alerts
-   Can switch an external circuit through a suitable relay module
-   Useful for learning Arduino, sensors, and basic automation

12. LIMITATIONS

-   A PIR sensor detects changes in infrared radiation; it does not
    identify a person.
-   It cannot reliably distinguish a human from an animal.
-   Detection range and sensitivity depend on the sensor model,
    placement, and environment.
-   Environmental changes may cause false triggering.
-   The supplied program does not include mobile notifications, event
    logging, camera recording, or a password-based arming system.
-   The outputs follow the PIR signal and are not latched after motion
    ends.

13. FUTURE SCOPE

The project can be improved by adding: - ESP8266 or ESP32 for
Wi-Fi-based monitoring - GSM module for SMS alerts - LCD or OLED display
for system status - Camera module for image capture - RFID or keypad for
arming and disarming - Battery backup - IoT dashboard and event logging

14. SAFETY PRECAUTIONS

-   Check the operating voltage and pin configuration of every module
    before connecting it.
-   Do not power a relay coil or high-current load directly from an
    Arduino I/O pin.
-   Use a relay module with a suitable driver and protection circuit.
-   Never connect mains AC directly to a breadboard or Arduino.
-   For mains-powered equipment, use a properly rated enclosed relay
    assembly, insulated terminals, suitable protection, and qualified
    electrical assistance.
-   Ensure the relay contacts are rated for the load, including any
    starting or inrush current.
-   Disconnect power before modifying circuit connections.

15. CONCLUSION

The Smart Motion Detection Security System demonstrates how an Arduino
UNO and PIR sensor can be used to build a basic motion-activated alert
system. When motion is detected, the relay, buzzer, and LED are
activated; when the PIR output returns LOW, they are deactivated. The
project provides practical experience in sensor interfacing, digital
input/output control, relay operation, and embedded-system programming.

PROJECT CREDIT ER. TAHIR INSIGHTS
