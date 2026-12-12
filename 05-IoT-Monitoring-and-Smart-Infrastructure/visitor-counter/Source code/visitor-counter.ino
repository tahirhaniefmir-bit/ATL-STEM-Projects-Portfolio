
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED CONFIGURATION
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET
);

// PHYSICAL SENSOR MAPPING
// Your sensor readings show reversed connections.

const int ENTRY_SENSOR = 6;  // Physical first sensor
const int EXIT_SENSOR  = 5;  // Physical second sensor

const int buzzer = 3;

// PEOPLE COUNTER
int peopleCount = 0;

// STATES
// 0 = READY
// 1 = ENTRY STARTED
// 2 = EXIT STARTED
// 3 = WAIT FOR BOTH SENSORS TO CLEAR

int state = 0;

unsigned long startTime = 0;
const unsigned long timeout = 3000;

// ACTIVE LOW SENSORS
#define DETECTED LOW


// OLED DISPLAY
void showDisplay(const char* status) {

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(15, 0);
  display.println("VISITOR COUNTER");

  display.drawLine(0, 13, 127, 13, SSD1306_WHITE);

  display.setCursor(20, 19);
  display.println("PEOPLE INSIDE");

  display.setTextSize(3);
  display.setCursor(48, 31);
  display.print(peopleCount);

  display.setTextSize(1);
  display.setCursor(0, 56);
  display.print("Status: ");
  display.print(status);

  display.display();
}


// ENTRY BEEP - ONE TIME
void entryBeep() {

  digitalWrite(buzzer, HIGH);
  delay(150);
  digitalWrite(buzzer, LOW);
}


// EXIT BEEP - TWO TIMES
void exitBeep() {

  for (int i = 0; i < 2; i++) {

    digitalWrite(buzzer, HIGH);
    delay(150);

    digitalWrite(buzzer, LOW);
    delay(150);
  }
}


// PERSON ENTERED
void personEntered() {

  peopleCount++;

  Serial.println("======================");
  Serial.println("PERSON ENTERED");

  Serial.print("PEOPLE INSIDE: ");
  Serial.println(peopleCount);

  Serial.println("======================");

  showDisplay("PERSON ENTERED");

  entryBeep();
}


// PERSON EXITED
void personExited() {

  if (peopleCount > 0) {
    peopleCount--;
  }

  Serial.println("======================");
  Serial.println("PERSON EXITED");

  Serial.print("PEOPLE INSIDE: ");
  Serial.println(peopleCount);

  Serial.println("======================");

  showDisplay("PERSON EXITED");

  exitBeep();
}


void setup() {

  Serial.begin(9600);

  pinMode(ENTRY_SENSOR, INPUT);
  pinMode(EXIT_SENSOR, INPUT);

  pinMode(buzzer, OUTPUT);

  digitalWrite(buzzer, LOW);

  // OLED INITIALIZATION
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {

    Serial.println("OLED NOT DETECTED!");

    while (true);
  }

  // WELCOME SCREEN
  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(15, 20);
  display.println("WELCOME");

  display.setTextSize(1);
  display.setCursor(20, 43);
  display.println("VISITOR COUNTER");

  display.display();

  delay(2000);

  showDisplay("READY");

  Serial.println("VISITOR COUNTER STARTED");
  Serial.println("ENTRY SENSOR: D6");
  Serial.println("EXIT SENSOR: D5");
  Serial.println("SYSTEM READY");
}


void loop() {

  // READ PHYSICAL SENSORS
  bool entry = (digitalRead(ENTRY_SENSOR) == DETECTED);
  bool exit  = (digitalRead(EXIT_SENSOR) == DETECTED);


  // STATE 0: WAITING
  if (state == 0) {

    // ENTRY: FIRST SENSOR D6
    if (entry && !exit) {

      state = 1;
      startTime = millis();

      Serial.println("ENTRY SENSOR DETECTED");
    }

    // EXIT: FIRST SENSOR D5
    else if (exit && !entry) {

      state = 2;
      startTime = millis();

      Serial.println("EXIT SENSOR DETECTED");
    }
  }


  // STATE 1: ENTRY SEQUENCE
  // D6 FIRST, THEN D5
  else if (state == 1) {

    if (exit) {

      personEntered();

      state = 3;
    }
  }


  // STATE 2: EXIT SEQUENCE
  // D5 FIRST, THEN D6
  else if (state == 2) {

    if (entry) {

      personExited();

      state = 3;
    }
  }


  // STATE 3: WAIT UNTIL BOTH SENSORS CLEAR
  else if (state == 3) {

    if (!entry && !exit) {

      state = 0;

      Serial.println("READY FOR NEXT PERSON");
    }
  }


  // DETECTION TIMEOUT
  if ((state == 1 || state == 2) &&
      millis() - startTime > timeout) {

    Serial.println("DETECTION TIMEOUT");

    state = 3;
  }

  delay(20);
}
