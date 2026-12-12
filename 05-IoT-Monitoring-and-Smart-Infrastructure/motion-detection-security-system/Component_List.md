SMART MOTION DETECTION SECURITY SYSTEM COMPONENT LIST

Project By: ER. TAHIR INSIGHTS Controller: Arduino UNO

S.NO. | COMPONENT NAME | QUANTITY | PURPOSE 1 | Arduino UNO | 1 | Main
microcontroller; reads the PIR sensor and controls the outputs. 2 | PIR
Motion Sensor (e.g. HC-SR501) | 1 | Detects movement through changes in
infrared radiation. 3 | 5V Relay Module (compatible with Arduino) | 1 |
Switches an external electrical circuit. 4 | Active Buzzer Module
(compatible with Arduino) | 1 | Produces an audible alert when motion is
detected. 5 | LED (any standard colour) | 1 | Provides a visual
indication when motion is detected. 6 | 220-ohm resistor | 1 | Limits
current through the LED. 7 | Breadboard | 1 | Supports temporary circuit
assembly. 8 | Jumper wires | As required | Connects the components. 9 |
USB data cable | 1 | Uploads the program and can power the Arduino
during testing. 10 | Suitable 5V power supply | 1, if required |
Supplies power when USB power is not used. 11 | External electrical load
| Optional | Device or circuit controlled by the relay contacts.

ARDUINO UNO PIN CONNECTIONS

PIR sensor: VCC -> 5V (verify the sensor’s rated supply) GND -> GND OUT
-> Digital pin 9

Relay module: VCC -> 5V (if supported by the module) GND -> GND IN ->
Digital pin 10

Buzzer module: Signal / positive input -> Digital pin 2 GND / negative
input -> GND

LED: Anode (+) -> Digital pin 7 through a 220-ohm resistor Cathode (-)
-> GND

IMPORTANT NOTES

1.  The HC-SR501 is a suggested PIR sensor model. Other PIR modules may
    have different voltage requirements or pin layouts.
2.  Use a relay module with a suitable driver circuit; do not connect a
    bare relay coil directly to an Arduino pin.
3.  Confirm whether the relay module is active LOW or active HIGH. The
    supplied sketch assumes active LOW.
4.  Use a buzzer module compatible with the Arduino output pin. A bare
    or high-current buzzer may require a transistor driver.
5.  Check the module labels and datasheets before making connections.
6.  Do not connect mains AC to a breadboard or Arduino. Mains switching
    requires a properly rated, enclosed, insulated assembly and
    qualified assistance.

PROJECT CREDIT ER. TAHIR INSIGHTS
