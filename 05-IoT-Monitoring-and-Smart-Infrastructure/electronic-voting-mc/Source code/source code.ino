
#include <Wire.h>
#include <Keypad.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <avr/pgmspace.h>

// ========== OLED ==========
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET
);

bool oledReady = false;

// ========== BLUETOOTH ==========
// HC-05 TXD -> Arduino D0 (RX)
// HC-05 RXD -> Arduino D1 (TX)
// Hardware Serial is shared with USB.

#define BT Serial

// ========== BUZZER ==========
#define BUZZER 10

// ========== KEYPAD ==========
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};

Keypad keypad = Keypad(
  makeKeymap(keys),
  rowPins,
  colPins,
  ROWS,
  COLS
);

// ========== VOTING DATA ==========
int candidateA = 0;
int candidateB = 0;
int candidateC = 0;
int totalVotes = 0;

// ========== ADMIN PASSWORD ==========
const char adminPassword[] = "2222";
char enteredPassword[5];

byte passwordIndex = 0;
bool adminMode = false;

// ========== I2C ADDRESS SCANNER ==========
byte findOLEDAddress() {

  byte addresses[] = {0x3C, 0x3D};

  for (byte i = 0; i < 2; i++) {

    Wire.beginTransmission(addresses[i]);

    if (Wire.endTransmission() == 0) {
      return addresses[i];
    }
  }

  return 0;
}

// ========== BUZZER ==========
void beep(int duration) {

  tone(BUZZER, 1000);
  delay(duration);
  noTone(BUZZER);
}

// ========== OLED HELPER ==========
void clearOLED() {

  if (!oledReady) return;

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
}

void updateOLED() {

  if (oledReady) {
    display.display();
  }
}

// ========== VOTING SCREEN ==========
void votingScreen() {

  clearOLED();

  if (oledReady) {

    display.setTextSize(1);

    display.setCursor(20, 0);
    display.println(F("SMART VOTING"));

    display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

    display.setCursor(5, 19);
    display.println(F("1. Candidate A"));

    display.setCursor(5, 30);
    display.println(F("2. Candidate B"));

    display.setCursor(5, 41);
    display.println(F("3. Candidate C"));

    display.setCursor(5, 54);
    display.println(F("A: ADMIN LOGIN"));

    updateOLED();
  }

  BT.println(F("VOTING MENU READY"));
}

// ========== CONFIRMATION ==========
void confirmation(byte candidate) {

  clearOLED();

  if (oledReady) {

    display.setTextSize(2);

    display.setCursor(5, 10);
    display.println(F("VOTE"));

    display.setCursor(5, 30);
    display.println(F("RECORDED!"));

    display.setTextSize(1);
    display.setCursor(5, 54);
    display.print(F("Candidate "));
    display.write('A' + candidate);

    updateOLED();
  }

  BT.print(F("Vote recorded: Candidate "));
  BT.println((char)('A' + candidate));

  beep(250);

  delay(1000);

  votingScreen();
}

// ========== ADMIN LOGIN ==========
void adminLoginScreen() {

  clearOLED();

  if (oledReady) {

    display.setTextSize(1);

    display.setCursor(20, 0);
    display.println(F("ADMIN LOGIN"));

    display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

    display.setCursor(5, 23);
    display.println(F("Enter 4-digit PIN:"));

    display.setCursor(5, 39);

    for (byte i = 0; i < passwordIndex; i++) {
      display.print('*');
      display.print(' ');
    }

    display.setCursor(5, 55);
    display.println(F("# Confirm  * Cancel"));

    updateOLED();
  }
}

// ========== SEND RESULTS ==========
void sendBluetoothResults() {

  BT.println();
  BT.println(F("SMART VOTING MACHINE"));
  BT.println(F("===================="));

  BT.print(F("Candidate A: "));
  BT.println(candidateA);

  BT.print(F("Candidate B: "));
  BT.println(candidateB);

  BT.print(F("Candidate C: "));
  BT.println(candidateC);

  BT.println(F("--------------------"));

  BT.print(F("TOTAL VOTES: "));
  BT.println(totalVotes);

  BT.println(F("===================="));
  BT.println(F("RESULTS SENT"));
}

// ========== DISPLAY RESULTS ==========
void showResults() {

  clearOLED();

  if (oledReady) {

    display.setTextSize(1);

    display.setCursor(25, 0);
    display.println(F("VOTING RESULTS"));

    display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

    display.setCursor(5, 18);
    display.print(F("Candidate A: "));
    display.println(candidateA);

    display.setCursor(5, 29);
    display.print(F("Candidate B: "));
    display.println(candidateB);

    display.setCursor(5, 40);
    display.print(F("Candidate C: "));
    display.println(candidateC);

    display.setCursor(5, 53);
    display.print(F("Total Votes: "));
    display.println(totalVotes);

    updateOLED();
  }

  BT.println();
  BT.println(F("VOTING RESULTS"));

  BT.print(F("Candidate A: "));
  BT.println(candidateA);

  BT.print(F("Candidate B: "));
  BT.println(candidateB);

  BT.print(F("Candidate C: "));
  BT.println(candidateC);

  BT.print(F("Total Votes: "));
  BT.println(totalVotes);

  beep(300);

  delay(5000);

  adminMode = false;

  votingScreen();
}

// ========== PASSWORD CHECK ==========
void checkPassword() {

  enteredPassword[passwordIndex] = '\0';

  if (strcmp(enteredPassword, adminPassword) == 0) {

    BT.println(F("ADMIN ACCESS GRANTED"));

    clearOLED();

    if (oledReady) {

      display.setTextSize(2);

      display.setCursor(5, 15);
      display.println(F("ACCESS"));

      display.setCursor(5, 38);
      display.println(F("GRANTED"));

      updateOLED();
    }

    beep(250);
    delay(1000);

    showResults();

  } else {

    BT.println(F("WRONG PASSWORD"));

    clearOLED();

    if (oledReady) {

      display.setTextSize(2);

      display.setCursor(5, 15);
      display.println(F("WRONG"));

      display.setCursor(5, 38);
      display.println(F("PASSWORD"));

      updateOLED();
    }

    beep(700);
    delay(1500);

    adminMode = false;

    votingScreen();
  }
}

// ========== SETUP ==========
void setup() {

  BT.begin(9600);

  pinMode(BUZZER, OUTPUT);
  noTone(BUZZER);

  Wire.begin();

  keypad.setDebounceTime(50);
  keypad.setHoldTime(500);

  BT.println();
  BT.println(F("=========================="));
  BT.println(F("SMART VOTING MACHINE"));
  BT.println(F("=========================="));

  // Check actual I2C response
  byte address = findOLEDAddress();

  if (address != 0) {

    if (display.begin(SSD1306_SWITCHCAPVCC, address)) {

      oledReady = true;

      BT.print(F("OLED ADDRESS: 0x"));
      BT.println(address, HEX);
    }
  }

  if (!oledReady) {
    BT.println(F("OLED NOT DETECTED"));
    BT.println(F("Voting without OLED"));
  }

  BT.println(F("HC-05 SERIAL READY"));
  BT.println(F("KEYPAD READY"));
  BT.println(F("BUZZER READY"));

  if (oledReady) {

    clearOLED();

    display.setTextSize(2);
    display.setCursor(10, 12);
    display.println(F("WELCOME"));

    display.setTextSize(1);
    display.setCursor(10, 40);
    display.println(F("Electronic Voting"));

    updateOLED();

    delay(2000);
  }

  votingScreen();

  BT.println(F("SYSTEM READY"));
  BT.println(F("1,2,3 = VOTE"));
  BT.println(F("A = ADMIN"));
}

// ========== MAIN LOOP ==========
void loop() {

  char key = keypad.getKey();

  if (key == NO_KEY) {
    return;
  }

  BT.print(F("KEY PRESSED: "));
  BT.println(key);

  // ADMIN MODE
  if (adminMode) {

    if (key >= '0' && key <= '9') {

      if (passwordIndex < 4) {

        enteredPassword[passwordIndex] = key;
        passwordIndex++;

        adminLoginScreen();

        beep(60);
      }
    }

    else if (key == '#') {

      if (passwordIndex == 4) {
        checkPassword();
      }
    }

    else if (key == '*') {

      adminMode = false;
      passwordIndex = 0;

      BT.println(F("ADMIN LOGIN CANCELLED"));

      votingScreen();
    }

    return;
  }

  // NORMAL VOTING
  if (key == '1') {

    candidateA++;
    totalVotes++;

    confirmation(0);
  }

  else if (key == '2') {

    candidateB++;
    totalVotes++;

    confirmation(1);
  }

  else if (key == '3') {

    candidateC++;
    totalVotes++;

    confirmation(2);
  }

  else if (key == 'A') {

    adminMode = true;
    passwordIndex = 0;
    enteredPassword[0] = '\0';

    BT.println(F("ADMIN LOGIN REQUESTED"));

    adminLoginScreen();
  }
}
