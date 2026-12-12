
#include <Wire.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <EEPROM.h>

// ---------------- OLED ----------------
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

// ---------------- RFID ----------------
#define RFID_SS_PIN 10
#define RFID_RST_PIN 9

MFRC522 rfid(RFID_SS_PIN, RFID_RST_PIN);

// ---------------- OUTPUT PINS ----------------
#define RED_LED 5
#define GREEN_LED 6
#define BUZZER 7

// ---------------- EEPROM ----------------
#define EEPROM_MARKER_1 0
#define EEPROM_MARKER_2 1
#define PHYSICS_STATUS 2
#define MATH_STATUS 3
#define BIOLOGY_STATUS 4
#define ENGLISH_STATUS 5

// ---------------- BOOK STATUS ----------------
bool physicsIssued = false;
bool mathIssued = false;
bool biologyIssued = false;
bool englishIssued = false;

// ---------------- DISPLAY FUNCTION ----------------
void showMessage(
  const __FlashStringHelper *line1,
  const __FlashStringHelper *line2,
  const __FlashStringHelper *line3
) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(0, 5);
  display.println(line1);

  display.setCursor(0, 25);
  display.println(line2);

  display.setCursor(0, 45);
  display.println(line3);

  display.display();
}

// ---------------- READY SCREEN ----------------
void showReadyScreen() {
  showMessage(
    F("LIBRARY MANAGEMENT"),
    F("RFID READY"),
    F("Scan Your Card")
  );
}

// ---------------- BUZZER ----------------
void issueBeep() {
  tone(BUZZER, 1000, 200);
  delay(250);
}

void returnBeep() {
  tone(BUZZER, 1000, 150);
  delay(250);
  tone(BUZZER, 1000, 150);
  delay(250);
}

void errorBeep() {
  tone(BUZZER, 300, 600);
  delay(650);
}

// ---------------- EEPROM ----------------
void loadBookStatus() {
  if (
    EEPROM.read(EEPROM_MARKER_1) != 0x4C ||
    EEPROM.read(EEPROM_MARKER_2) != 0x42
  ) {
    EEPROM.update(EEPROM_MARKER_1, 0x4C);
    EEPROM.update(EEPROM_MARKER_2, 0x42);

    EEPROM.update(PHYSICS_STATUS, 0);
    EEPROM.update(MATH_STATUS, 0);
    EEPROM.update(BIOLOGY_STATUS, 0);
    EEPROM.update(ENGLISH_STATUS, 0);
  }

  physicsIssued = EEPROM.read(PHYSICS_STATUS);
  mathIssued = EEPROM.read(MATH_STATUS);
  biologyIssued = EEPROM.read(BIOLOGY_STATUS);
  englishIssued = EEPROM.read(ENGLISH_STATUS);
}

void savePhysicsStatus() {
  EEPROM.update(PHYSICS_STATUS, physicsIssued ? 1 : 0);
}

void saveMathStatus() {
  EEPROM.update(MATH_STATUS, mathIssued ? 1 : 0);
}

void saveBiologyStatus() {
  EEPROM.update(BIOLOGY_STATUS, biologyIssued ? 1 : 0);
}

void saveEnglishStatus() {
  EEPROM.update(ENGLISH_STATUS, englishIssued ? 1 : 0);
}

// ---------------- UID CHECK ----------------
bool isPhysicsCard() {
  if (rfid.uid.size != 4) return false;

  return (
    rfid.uid.uidByte[0] == 0x23 &&
    rfid.uid.uidByte[1] == 0x4B &&
    rfid.uid.uidByte[2] == 0x13 &&
    rfid.uid.uidByte[3] == 0xE5
  );
}

bool isMathCard() {
  if (rfid.uid.size != 4) return false;

  return (
    rfid.uid.uidByte[0] == 0x52 &&
    rfid.uid.uidByte[1] == 0x8D &&
    rfid.uid.uidByte[2] == 0x14 &&
    rfid.uid.uidByte[3] == 0x6A
  );
}

// BIOLOGY CARD: 59 FB 15 05
bool isBiologyCard() {
  if (rfid.uid.size != 4) return false;

  return (
    rfid.uid.uidByte[0] == 0x59 &&
    rfid.uid.uidByte[1] == 0xFB &&
    rfid.uid.uidByte[2] == 0x15 &&
    rfid.uid.uidByte[3] == 0x05
  );
}

// ENGLISH CARD: 84 F1 E6 00
bool isEnglishCard() {
  if (rfid.uid.size != 4) return false;

  return (
    rfid.uid.uidByte[0] == 0x84 &&
    rfid.uid.uidByte[1] == 0xF1 &&
    rfid.uid.uidByte[2] == 0xE6 &&
    rfid.uid.uidByte[3] == 0x00
  );
}

// ---------------- SERIAL UID ----------------
void printCardUID() {
  Serial.print(F("CARD UID: "));

  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) {
      Serial.print('0');
    }

    Serial.print(rfid.uid.uidByte[i], HEX);

    if (i < rfid.uid.size - 1) {
      Serial.print(' ');
    }
  }

  Serial.println();
}

// ---------------- ISSUE PHYSICS ----------------
void issuePhysics() {
  physicsIssued = true;
  savePhysicsStatus();

  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);

  showMessage(
    F("BOOK ISSUED"),
    F("Physics"),
    F("Book ID: B001")
  );

  Serial.println(F("----------------------"));
  Serial.println(F("BOOK ISSUED"));
  Serial.println(F("Book: Physics"));
  Serial.println(F("Book ID: B001"));
  Serial.println(F("----------------------"));

  issueBeep();
  delay(1800);

  digitalWrite(RED_LED, LOW);
}

// ---------------- RETURN PHYSICS ----------------
void returnPhysics() {
  physicsIssued = false;
  savePhysicsStatus();

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);

  showMessage(
    F("BOOK RETURNED"),
    F("Physics"),
    F("Book ID: B001")
  );

  Serial.println(F("----------------------"));
  Serial.println(F("BOOK RETURNED"));
  Serial.println(F("Book: Physics"));
  Serial.println(F("Book ID: B001"));
  Serial.println(F("----------------------"));

  returnBeep();
  delay(1800);

  digitalWrite(GREEN_LED, LOW);
}

// ---------------- ISSUE MATHEMATICS ----------------
void issueMath() {
  mathIssued = true;
  saveMathStatus();

  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);

  showMessage(
    F("BOOK ISSUED"),
    F("Mathematics"),
    F("Book ID: B002")
  );

  Serial.println(F("----------------------"));
  Serial.println(F("BOOK ISSUED"));
  Serial.println(F("Book: Mathematics"));
  Serial.println(F("Book ID: B002"));
  Serial.println(F("----------------------"));

  issueBeep();
  delay(1800);

  digitalWrite(RED_LED, LOW);
}

// ---------------- RETURN MATHEMATICS ----------------
void returnMath() {
  mathIssued = false;
  saveMathStatus();

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);

  showMessage(
    F("BOOK RETURNED"),
    F("Mathematics"),
    F("Book ID: B002")
  );

  Serial.println(F("----------------------"));
  Serial.println(F("BOOK RETURNED"));
  Serial.println(F("Book: Mathematics"));
  Serial.println(F("Book ID: B002"));
  Serial.println(F("----------------------"));

  returnBeep();
  delay(1800);

  digitalWrite(GREEN_LED, LOW);
}

// ---------------- ISSUE BIOLOGY ----------------
void issueBiology() {
  biologyIssued = true;
  saveBiologyStatus();

  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);

  showMessage(
    F("BOOK ISSUED"),
    F("Biology"),
    F("Book ID: B003")
  );

  Serial.println(F("----------------------"));
  Serial.println(F("BOOK ISSUED"));
  Serial.println(F("Book: Biology"));
  Serial.println(F("Book ID: B003"));
  Serial.println(F("----------------------"));

  issueBeep();
  delay(1800);

  digitalWrite(RED_LED, LOW);
}

// ---------------- RETURN BIOLOGY ----------------
void returnBiology() {
  biologyIssued = false;
  saveBiologyStatus();

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);

  showMessage(
    F("BOOK RETURNED"),
    F("Biology"),
    F("Book ID: B003")
  );

  Serial.println(F("----------------------"));
  Serial.println(F("BOOK RETURNED"));
  Serial.println(F("Book: Biology"));
  Serial.println(F("Book ID: B003"));
  Serial.println(F("----------------------"));

  returnBeep();
  delay(1800);

  digitalWrite(GREEN_LED, LOW);
}

// ---------------- ISSUE ENGLISH ----------------
void issueEnglish() {
  englishIssued = true;
  saveEnglishStatus();

  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);

  showMessage(
    F("BOOK ISSUED"),
    F("English"),
    F("Book ID: B004")
  );

  Serial.println(F("----------------------"));
  Serial.println(F("BOOK ISSUED"));
  Serial.println(F("Book: English"));
  Serial.println(F("Book ID: B004"));
  Serial.println(F("----------------------"));

  issueBeep();
  delay(1800);

  digitalWrite(RED_LED, LOW);
}

// ---------------- RETURN ENGLISH ----------------
void returnEnglish() {
  englishIssued = false;
  saveEnglishStatus();

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);

  showMessage(
    F("BOOK RETURNED"),
    F("English"),
    F("Book ID: B004")
  );

  Serial.println(F("----------------------"));
  Serial.println(F("BOOK RETURNED"));
  Serial.println(F("Book: English"));
  Serial.println(F("Book ID: B004"));
  Serial.println(F("----------------------"));

  returnBeep();
  delay(1800);

  digitalWrite(GREEN_LED, LOW);
}

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(9600);
  delay(500);

  Serial.println(F("LIBRARY MANAGEMENT SYSTEM"));
  Serial.println(F("Starting system..."));

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(BUZZER, LOW);

  // EXACT OLED INITIALIZATION FROM YOUR WORKING TEST
  Wire.begin();

  Serial.println(F("Initializing OLED..."));

  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_ADDRESS
      )) {
    Serial.println(F("OLED INITIALIZATION FAILED"));
    while (1) {
      delay(100);
    }
  }

  Serial.println(F("OLED INITIALIZED SUCCESSFULLY"));

  showMessage(
    F("LIBRARY MANAGEMENT"),
    F("Starting System"),
    F("Please Wait...")
  );

  delay(1500);

  // RFID INITIALIZATION
  Serial.println(F("Initializing RFID..."));

  SPI.begin();
  rfid.PCD_Init();
  delay(50);

  byte version = rfid.PCD_ReadRegister(
    MFRC522::VersionReg
  );

  Serial.print(F("RFID VERSION: 0x"));
  Serial.println(version, HEX);

  if (version == 0x00 || version == 0xFF) {
    Serial.println(F("RFID NOT DETECTED"));

    showMessage(
      F("RFID ERROR"),
      F("Reader Not Found"),
      F("Check Wiring")
    );

    while (1) {
      delay(100);
    }
  }

  // LOAD SAVED BOOK STATUS
  loadBookStatus();

  Serial.println(F("RFID INITIALIZED"));
  Serial.println(F("EEPROM STATUS LOADED"));
  Serial.println(F("SYSTEM READY"));

  showReadyScreen();
}

// ---------------- MAIN LOOP ----------------
void loop() {

  if (!rfid.PICC_IsNewCardPresent()) {
    return;
  }

  if (!rfid.PICC_ReadCardSerial()) {
    return;
  }

  Serial.println();
  Serial.println(F("CARD DETECTED"));

  printCardUID();

  if (isPhysicsCard()) {

    if (physicsIssued) {
      returnPhysics();
    } else {
      issuePhysics();
    }

  } else if (isMathCard()) {

    if (mathIssued) {
      returnMath();
    } else {
      issueMath();
    }

  } else if (isBiologyCard()) {

    if (biologyIssued) {
      returnBiology();
    } else {
      issueBiology();
    }

  } else if (isEnglishCard()) {

    if (englishIssued) {
      returnEnglish();
    } else {
      issueEnglish();
    }

  } else {

    Serial.println(F("UNREGISTERED CARD"));

    showMessage(
      F("ACCESS DENIED"),
      F("Unknown Card"),
      F("Not Registered")
    );

    digitalWrite(RED_LED, HIGH);
    errorBeep();

    for (byte i = 0; i < 3; i++) {
      digitalWrite(RED_LED, LOW);
      delay(150);
      digitalWrite(RED_LED, HIGH);
      delay(150);
    }

    digitalWrite(RED_LED, LOW);
  }

  // STOP RFID COMMUNICATION
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  delay(500);
  showReadyScreen();
}
