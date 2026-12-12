1. Arduino Libraries Required

Install the following libraries through Arduino IDE Library Manager:

1. MFRC522
2. Adafruit GFX Library
3. Adafruit SSD1306
4. Servo

The SPI and Wire libraries are included with the Arduino environment.

---

2. PROGRAM 1: RFID CARD IDENTIFICATION PROGRAM

Purpose

This is the first program that must be uploaded to the Arduino UNO.

Its purpose is to read the unique identification number (UID) of each RFID card using the RC522 module.

The UID is displayed in the Arduino Serial Monitor.

This program is used only to identify and record the cards. It is not the final operating program.

Procedure

1. Connect the RC522 RFID reader to the Arduino UNO according to the connection table.
2. Open Arduino IDE.
3. Install the MFRC522 library.
4. Copy the RFID Card Identification Program below.
5. Upload the program to Arduino UNO.
6. Open the Serial Monitor.
7. Select a baud rate of 9600.
8. Place the first RFID card near the RC522 reader.
9. Record the UID displayed in the Serial Monitor.
10. Repeat the same process for the second RFID card.

RFID Card Identification Code

File name: "rfid-card-identification.ino"

/*
  PROJECT: ATL-003 SMART DESK ORGANISER

  PROGRAM: RFID CARD IDENTIFICATION

  PURPOSE:
  Reads the unique identification number (UID)
  of an RFID card using the RC522 module.
*/

#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10
#define RST_PIN 9

MFRC522 rfid(SS_PIN, RST_PIN);

void setup() {

  Serial.begin(9600);

  SPI.begin();
  rfid.PCD_Init();

  Serial.println("SMART DESK ORGANISER");
  Serial.println("RFID CARD IDENTIFICATION");
  Serial.println("-------------------------");
  Serial.println("Place RFID card near reader.");
}

void loop() {

  // Check for a new RFID card
  if (!rfid.PICC_IsNewCardPresent()) {
    return;
  }

  // Read the RFID card
  if (!rfid.PICC_ReadCardSerial()) {
    return;
  }

  Serial.println();
  Serial.println("RFID CARD DETECTED!");

  Serial.print("CARD UID: ");

  // Display the UID in hexadecimal format
  for (byte i = 0; i < rfid.uid.size; i++) {

    if (rfid.uid.uidByte[i] < 0x10) {
      Serial.print("0");
    }

    Serial.print(rfid.uid.uidByte[i], HEX);

    if (i < rfid.uid.size - 1) {
      Serial.print(" ");
    }
  }

  Serial.println();
  Serial.println("-------------------------");

  // Stop communication with the card
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  delay(1000);
}

Example Serial Monitor Output

The following is an example. Your actual RFID card UIDs will be different.

SMART DESK ORGANISER
RFID CARD IDENTIFICATION
-------------------------

RFID CARD DETECTED!
CARD UID: DE AD BE EF
-------------------------

RFID CARD DETECTED!
CARD UID: 11 22 33 44
-------------------------

3. HOW TO ENTER RFID CARD IDs INTO THE MAIN PROGRAM

After identifying both cards, record their UIDs.

For example:

RFID Card| Assigned Compartment| Example UID
Card 1| Sharpener and Eraser| DE AD BE EF
Card 2| Pens| 11 22 33 44

Important: The above UIDs are only examples. You must use the actual UIDs displayed by your RFID reader.

In the main program, find the following section:

byte card1UID[] = {
  0xDE, 0xAD, 0xBE, 0xEF
};

byte card2UID[] = {
  0x11, 0x22, 0x33, 0x44
};

Replace the example values with your actual card UIDs.

For example, if your Serial Monitor displays:

- Card 1: A1 B2 C3 D4
- Card 2: 12 34 56 78

Enter them as:

byte card1UID[] = {
  0xA1, 0xB2, 0xC3, 0xD4
};

byte card2UID[] = {
  0x12, 0x34, 0x56, 0x78
};

Keep the "0x" prefix before each hexadecimal value.

If your RFID cards have seven-byte UIDs instead of four-byte UIDs, the arrays will need to contain all seven bytes. The main program below compares UID lengths automatically.

---

4. PROGRAM 2: MAIN SMART DESK ORGANISER PROGRAM

Purpose

This is the final operating program of the Smart Desk Organiser.

It identifies RFID cards, checks their authorisation, controls the two servo motors and displays the system status on the OLED display.

Before uploading this program: Replace the example RFID UIDs with the actual UIDs obtained from Program 1.

Main Arduino Code


/*
  PROJECT: ATL-003 SMART DESK ORGANISER

  MAIN OPERATING PROGRAM

  FUNCTIONS:
  1. Reads RFID cards using RC522.
  2. Identifies two authorised cards.
  3. Card 1 opens the sharpener and eraser compartment.
  4. Card 2 opens the pen compartment.
  5. Displays messages on OLED.
  6. Automatically closes compartments after 5 seconds.
*/

#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---------------- PIN CONFIGURATION ----------------

// RFID RC522
#define SS_PIN 10
#define RST_PIN 9

// Servo motors
#define SERVO1_PIN 5
#define SERVO2_PIN 6

// OLED configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

// ---------------- OBJECTS ----------------

MFRC522 rfid(SS_PIN, RST_PIN);

Servo servo1;
Servo servo2;

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

// ---------------- RFID CARD IDs ----------------

// REPLACE THESE EXAMPLE UIDs
// WITH YOUR ACTUAL RFID CARD UIDs.

byte card1UID[] = {
  0xDE, 0xAD, 0xBE, 0xEF
};

byte card2UID[] = {
  0x11, 0x22, 0x33, 0x44
};

const byte card1Length = sizeof(card1UID);
const byte card2Length = sizeof(card2UID);

// ---------------- SERVO SETTINGS ----------------

// Adjust these angles according to the mechanism.

const int SERVO1_CLOSED = 0;
const int SERVO1_OPEN = 90;

const int SERVO2_CLOSED = 0;
const int SERVO2_OPEN = 90;

const unsigned long OPEN_TIME = 5000;

// ---------------- SYSTEM VARIABLES ----------------

bool oledReady = false;

bool compartment1Open = false;
bool compartment2Open = false;

unsigned long compartment1Time = 0;
unsigned long compartment2Time = 0;

// ---------------- OLED DISPLAY ----------------

void showMessage(const char* line1, const char* line2) {

  if (!oledReady) {
    return;
  }

  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 15);
  display.println(line1);

  display.setCursor(0, 35);
  display.println(line2);

  display.display();
}

// ---------------- RFID UID COMPARISON ----------------

bool checkUID(byte storedUID[], byte storedLength) {

  if (rfid.uid.size != storedLength) {
    return false;
  }

  for (byte i = 0; i < storedLength; i++) {

    if (rfid.uid.uidByte[i] != storedUID[i]) {
      return false;
    }
  }

  return true;
}

// ---------------- OPEN COMPARTMENT 1 ----------------

void openCompartment1() {

  servo1.write(SERVO1_OPEN);

  compartment1Open = true;
  compartment1Time = millis();

  showMessage(
    "CARD 1 ACCEPTED",
    "SHARPENER/ERASER OPEN"
  );

  Serial.println("CARD 1 IDENTIFIED");
  Serial.println("COMPARTMENT 1 OPENED");
}

// ---------------- OPEN COMPARTMENT 2 ----------------

void openCompartment2() {

  servo2.write(SERVO2_OPEN);

  compartment2Open = true;
  compartment2Time = millis();

  showMessage(
    "CARD 2 ACCEPTED",
    "PENS COMPARTMENT OPEN"
  );

  Serial.println("CARD 2 IDENTIFIED");
  Serial.println("COMPARTMENT 2 OPENED");
}

// ---------------- AUTOMATIC CLOSING ----------------

void updateServos() {

  if (compartment1Open &&
      millis() - compartment1Time >= OPEN_TIME) {

    servo1.write(SERVO1_CLOSED);

    compartment1Open = false;

    Serial.println("COMPARTMENT 1 CLOSED");

    showMessage(
      "COMPARTMENT 1",
      "CLOSED"
    );
  }

  if (compartment2Open &&
      millis() - compartment2Time >= OPEN_TIME) {

    servo2.write(SERVO2_CLOSED);

    compartment2Open = false;

    Serial.println("COMPARTMENT 2 CLOSED");

    showMessage(
      "COMPARTMENT 2",
      "CLOSED"
    );
  }
}

// ---------------- SETUP ----------------

void setup() {

  Serial.begin(9600);

  SPI.begin();
  rfid.PCD_Init();

  // Attach servo motors
  servo1.attach(SERVO1_PIN);
  servo2.attach(SERVO2_PIN);

  // Keep both compartments closed initially
  servo1.write(SERVO1_CLOSED);
  servo2.write(SERVO2_CLOSED);

  // Initialise OLED
  if (display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_ADDRESS
      )) {

    oledReady = true;

    showMessage(
      "SMART DESK",
      "ORGANISER READY"
    );

  } else {

    Serial.println("OLED NOT DETECTED");
    Serial.println("RFID SYSTEM WILL CONTINUE");
  }

  Serial.println();
  Serial.println("SMART DESK ORGANISER");
  Serial.println("SYSTEM INITIALISED");
  Serial.println("SCAN RFID CARD");
}

// ---------------- MAIN LOOP ----------------

void loop() {

  // Update automatic compartment closing
  updateServos();

  // Check for a new RFID card
  if (!rfid.PICC_IsNewCardPresent()) {
    return;
  }

  // Read the card UID
  if (!rfid.PICC_ReadCardSerial()) {
    return;
  }

  Serial.println();
  Serial.println("RFID CARD DETECTED");

  // Identify Card 1
  if (checkUID(card1UID, card1Length)) {

    openCompartment1();
  }

  // Identify Card 2
  else if (checkUID(card2UID, card2Length)) {

    openCompartment2();
  }

  // Unknown card
  else {

    showMessage(
      "ACCESS DENIED",
      "UNKNOWN RFID CARD"
    );

    Serial.println("UNKNOWN CARD");
    Serial.println("ACCESS DENIED");
  }

  // Stop communication with the card
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  delay(500);
}

---

5. HOW TO UPLOAD AND RUN THE COMPLETE PROJECT

Follow these steps in the correct order.

Step 1: Assemble the Hardware

Connect the Arduino UNO, RC522 reader, OLED display and two servo motors according to the circuit connection tables.

Check the power supply connections before switching on the system.

Step 2: Identify RFID Cards

Upload "rfid-card-identification.ino".

Open the Serial Monitor at 9600 baud and scan both RFID cards.

Record their UIDs.

Step 3: Configure the Main Program

Open "smart-desk-organiser.ino".

Find the RFID UID arrays and replace the sample UIDs with your actual card UIDs.

Save the program.

Step 4: Upload the Main Program

Select the Arduino UNO board and the correct COM port.

Upload "smart-desk-organiser.ino".

Step 5: Test Card 1

Scan Card 1.

Expected result:

- Arduino identifies Card 1.
- OLED displays CARD 1 ACCEPTED.
- Servo Motor 1 opens the sharpener and eraser compartment.
- The compartment closes automatically after five seconds.

Step 6: Test Card 2

Scan Card 2.

Expected result:

- Arduino identifies Card 2.
- OLED displays CARD 2 ACCEPTED.
- Servo Motor 2 opens the pen compartment.
- The compartment closes automatically after five seconds.

Step 7: Test an Unauthorised Card

Scan a card whose UID has not been registered.

Expected result:

- OLED displays ACCESS DENIED.
- Neither compartment opens.

---

6. TROUBLESHOOTING

Problem| Possible Solution
RFID reader does not detect cards| Check RC522 wiring, 3.3V supply and SPI connections
RFID card is not recognised| Check that the UID entered in the main code matches the actual UID
OLED display is blank| Check SDA, SCL, power, display type and I2C address
Servo motor does not move| Check signal pin, external power supply and common ground
Servo moves in the wrong direction| Adjust the open and closed angles
Arduino resets when servo moves| Use a suitable separate regulated servo supply
Code does not compile| Check that all required libraries are installed

---

7. IMPORTANT TECHNICAL NOTES

1. The RFID Card Identification Program and the Main Smart Desk Organiser Program are two separate programs. Upload the identification program first, then upload the main program.
2. Do not leave the example RFID UIDs in the main program. Replace them with the actual card UIDs.
3. The example code assumes a four-byte UID, but the UID comparison function also supports other lengths when the corresponding arrays contain all UID bytes.
4. The servo positions of 0° and 90° are example settings. Adjust them according to the physical compartment mechanism.
5. The OLED program assumes an SSD1306 128 × 64 display at address 0x3C.
6. The OLED is optional for RFID and servo operation in this code. If the OLED is not detected, the system can continue operating and print a message in the Serial Monitor.
7. Keep the electronic components protected from moisture and mechanical damage.

Safety and reliability note: RFID UIDs are identifiers, not secure authentication credentials. This project is an educational access-control demonstration, not a security-grade locking system.

---

