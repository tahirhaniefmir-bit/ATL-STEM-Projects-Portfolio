PROJECT DOCUMENTATION

ATL-003 – SMART DESK ORGANISER

1. Introduction

The Smart Desk Organiser is an automated storage system developed using Arduino UNO, an RFID reader, two servo motors and an OLED display. It provides controlled access to two separate compartments through RFID authentication.

2. System Architecture

The Arduino UNO acts as the main controller. The RC522 RFID module reads the RFID card UID and sends it to the Arduino. The Arduino compares the UID with the authorised card records and controls the appropriate servo motor. The OLED display provides feedback to the user.

3. Working Process

- The system starts and displays a welcome message.
- The user scans an RFID card near the RC522 reader.
- The Arduino reads the card UID.
- The UID is compared with the registered card IDs.
- An authorised card activates its assigned servo motor.
- The corresponding compartment opens.
- The OLED displays an access-granted message.
- After a programmed delay, the compartment closes.
- An unauthorised card does not activate either servo and an access-denied message is displayed.

4. Suggested Pin Connections

RC522 RFID Module to Arduino UNO

RC522 Pin| Arduino UNO
SDA / SS| D10
SCK| D13
MOSI| D11
MISO| D12
RST| D9
3.3V| 3.3V
GND| GND

OLED Display (I2C)

OLED Pin| Arduino UNO
VCC| Supply supported by module
GND| GND
SDA| A4
SCL| A5

Servo Motors

Servo| Arduino UNO
Servo 1 Signal| D5
Servo 2 Signal| D6
Both Servo VCC| External regulated 5V supply
Both Servo GND| Common GND

5. Software Requirements

- Arduino IDE
- MFRC522 RFID library
- Servo library
- Adafruit SSD1306 and Adafruit GFX libraries, if using a compatible SSD1306 OLED

6. Important Technical Notes

- The RC522 module operates at 3.3V. Do not connect its power pin to 5V.
- Use a suitable regulated external 5V supply for the servo motors.
- Connect the external supply ground to Arduino GND.
- Do not power two servo motors from the Arduino UNO 5V pin.
- Verify the OLED's voltage requirements and I2C address before use.
- Register the actual RFID card UIDs in the Arduino program.
- RFID UID matching is suitable for an educational demonstration, not high-security access control.

7. Testing

1. Power on the Arduino and check the OLED welcome message.
2. Scan the RFID card assigned to Compartment 1.
3. Verify that Servo 1 opens the first compartment.
4. Scan the card assigned to Compartment 2.
5. Verify that Servo 2 opens the second compartment.
6. Scan an unregistered card and check that access is denied.
7. Verify that both compartments return to their closed positions.

8. Safety and Precautions

- Keep the circuit wiring insulated and properly secured.
- Avoid forcing the compartment doors against the servo movement.
- Ensure the servo arms are mechanically aligned.
- Disconnect power before changing circuit connections.

9. Future Improvements

The project can be improved by adding a buzzer, more compartments, a keypad, Bluetooth connectivity, or an access log.

10. Conclusion

The Smart Desk Organiser is a practical demonstration of RFID-based identification and automated compartment control. It helps students understand microcontrollers, SPI communication, I2C displays, servo motors and embedded-system programming.