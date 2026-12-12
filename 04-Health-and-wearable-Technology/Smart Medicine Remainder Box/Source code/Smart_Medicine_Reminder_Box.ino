#include <Wire.h>
#include <RTClib.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Keypad.h>
#include <Servo.h>

// ---------- Display / RTC ----------
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDR 0x3C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
RTC_DS3231 rtc;

// ---------- Pin assignments (Arduino Nano) ----------
const byte MENU_BUTTON = 2;       // press: enter edit / move to next slot
const byte ACK_BUTTON = 3;        // press: acknowledge alarm / save edited time
const byte SERVO_PIN = 12;
const byte BUZZER_PIN = A3;
const byte RED_LED = A0;
const byte YELLOW_LED = A1;
const byte GREEN_LED = A2;

// 4x4 keypad uses D4-D11
const byte ROWS = 4, COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {4, 5, 6, 7};
byte colPins[COLS] = {8, 9, 10, 11};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

Servo lidServo;

// Six daily reminder times, stored as minutes after midnight.
const byte ALARM_COUNT = 6;
int alarmMinutes[ALARM_COUNT] = {
  8 * 60, 11 * 60, 13 * 60 + 30, 16 * 60, 20 * 60, 22 * 60
};
const char* alarmNames[ALARM_COUNT] = {
  "Morning", "Late morning", "Afternoon", "Evening", "Night", "Bedtime"
};

bool editing = false;
byte editSlot = 0;
char timeEntry[5] = "";
byte entryLength = 0;

bool alarmActive = false;
bool lidOpen = false;
unsigned long alarmStartedAt = 0;
unsigned long lastBeepAt = 0;
bool beepOn = false;
const unsigned long AUTO_CLOSE_MS = 30000UL;
const unsigned long BEEP_INTERVAL_MS = 700UL;
const int LID_OPEN_ANGLE = 90;
const int LID_CLOSED_ANGLE = 0;

// Prevent an alarm from triggering repeatedly during the same date/minute.
uint32_t lastFiredDate[ALARM_COUNT] = {0, 0, 0, 0, 0, 0};

bool lastMenuReading = HIGH, lastAckReading = HIGH;
unsigned long lastButtonChange = 0;
const unsigned long DEBOUNCE_MS = 35;

uint32_t dateKey(const DateTime& t) {
  return (uint32_t)t.year() * 10000UL + (uint32_t)t.month() * 100UL + t.day();
}

void openLid() {
  lidServo.write(LID_OPEN_ANGLE);
  lidOpen = true;
}

void closeLid() {
  lidServo.write(LID_CLOSED_ANGLE);
  lidOpen = false;
}

void stopAlarm() {
  noTone(BUZZER_PIN);
  beepOn = false;
  alarmActive = false;
  closeLid();
}

void beginAlarm(byte slot, const DateTime& now) {
  alarmActive = true;
  alarmStartedAt = millis();
  lastBeepAt = 0;
  beepOn = false;
  openLid();
  lastFiredDate[slot] = dateKey(now);
}

void checkAlarms(const DateTime& now) {
  if (alarmActive || now.second() > 1) return;
  int currentMinute = now.hour() * 60 + now.minute();
  uint32_t today = dateKey(now);
  for (byte i = 0; i < ALARM_COUNT; i++) {
    if (currentMinute == alarmMinutes[i] && lastFiredDate[i] != today) {
      beginAlarm(i, now);
      break;
    }
  }
}

void updateBuzzer() {
  if (!alarmActive) return;
  unsigned long nowMs = millis();
  if (nowMs - lastBeepAt >= BEEP_INTERVAL_MS) {
    lastBeepAt = nowMs;
    beepOn = !beepOn;
    if (beepOn) tone(BUZZER_PIN, 2200);
    else noTone(BUZZER_PIN);
  }
  if (nowMs - alarmStartedAt >= AUTO_CLOSE_MS) stopAlarm();
}

int minutesUntilNext(const DateTime& now, byte& nextSlot) {
  int current = now.hour() * 60 + now.minute();
  int best = 24 * 60 + 1;
  for (byte i = 0; i < ALARM_COUNT; i++) {
    int delta = alarmMinutes[i] - current;
    if (delta <= 0) delta += 24 * 60;
    if (delta < best) {
      best = delta;
      nextSlot = i;
    }
  }
  return best;
}

void printTime12h(int totalMinutes, char* outText, size_t outSize) {
  int hour24 = totalMinutes / 60;
  int minute = totalMinutes % 60;
  int hour12 = hour24 % 12;
  if (hour12 == 0) hour12 = 12;
  snprintf(outText, outSize, "%02d:%02d %s", hour12, minute, hour24 < 12 ? "AM" : "PM");
}

void drawClockScreen(const DateTime& now) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(F("SMART MEDICINE BOX"));
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(0, 16);
  int h = now.hour() % 12;
  if (h == 0) h = 12;
  if (h < 10) display.print('0');
  display.print(h);
  display.print(':');
  if (now.minute() < 10) display.print('0');
  display.print(now.minute());
  display.setTextSize(1);
  display.setCursor(88, 23);
  display.print(now.hour() < 12 ? F("AM") : F("PM"));

  display.setCursor(0, 40);
  display.print(F("Date: "));
  if (now.day() < 10) display.print('0');
  display.print(now.day()); display.print('/');
  if (now.month() < 10) display.print('0');
  display.print(now.month()); display.print('/');
  display.print(now.year());

  byte nextSlot = 0;
  int delta = minutesUntilNext(now, nextSlot);
  char nextText[16];
  printTime12h(alarmMinutes[nextSlot], nextText, sizeof(nextText));
  display.setCursor(0, 53);
  display.print(F("Next: "));
  display.print(nextText);
  display.display();
}

void drawAlarmScreen(const DateTime& now) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(F("*** MEDICINE TIME ***"));
  display.drawLine(0, 11, 127, 11, SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(0, 20);
  display.println(F("TAKE DOSE"));
  display.setTextSize(1);
  display.setCursor(0, 43);
  display.println(F("Lid is open - buzzer ON"));
  display.setCursor(0, 55);
  display.println(F("Press ACK when done"));
  display.display();
}

void drawEditScreen() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(F("EDIT REMINDER TIME"));
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);
  display.setCursor(0, 17);
  display.print(F("Slot "));
  display.print(editSlot + 1);
  display.print(F(": "));
  display.println(alarmNames[editSlot]);
  display.setCursor(0, 31);
  display.print(F("Current: "));
  char currentText[16];
  printTime12h(alarmMinutes[editSlot], currentText, sizeof(currentText));
  display.println(currentText);
  display.setCursor(0, 44);
  display.print(F("New HHMM: "));
  for (byte i = 0; i < entryLength; i++) display.print(timeEntry[i]);
  display.setCursor(0, 56);
  display.print(F("#=Save  *=Clear  A=Next"));
  display.display();
}

void saveEditedTime() {
  if (entryLength != 4) return;
  int hh = (timeEntry[0] - '0') * 10 + (timeEntry[1] - '0');
  int mm = (timeEntry[2] - '0') * 10 + (timeEntry[3] - '0');
  if (hh > 23 || mm > 59) {
    entryLength = 0;
    timeEntry[0] = '\0';
    return;
  }
  alarmMinutes[editSlot] = hh * 60 + mm;
  editing = false;
  entryLength = 0;
  timeEntry[0] = '\0';
}

void handleKeypad() {
  char key = keypad.getKey();
  if (!key) return;

  if (!editing) {
    // A enters edit mode; other keys are ignored during normal display.
    if (key == 'A') {
      editing = true;
      editSlot = 0;
      entryLength = 0;
      timeEntry[0] = '\0';
    }
    return;
  }

  if (key >= '0' && key <= '9') {
    if (entryLength < 4) {
      timeEntry[entryLength++] = key;
      timeEntry[entryLength] = '\0';
    }
  } else if (key == '*') {
    entryLength = 0;
    timeEntry[0] = '\0';
  } else if (key == '#') {
    saveEditedTime();
  } else if (key == 'A') {
    editSlot = (editSlot + 1) % ALARM_COUNT;
    entryLength = 0;
    timeEntry[0] = '\0';
  }
}

void handleButtons() {
  unsigned long nowMs = millis();
  bool menuReading = digitalRead(MENU_BUTTON);
  bool ackReading = digitalRead(ACK_BUTTON);

  if (menuReading != lastMenuReading && nowMs - lastButtonChange > DEBOUNCE_MS) {
    lastButtonChange = nowMs;
    if (menuReading == LOW) {
      if (!editing) {
        editing = true;
        editSlot = 0;
        entryLength = 0;
        timeEntry[0] = '\0';
      } else {
        editSlot = (editSlot + 1) % ALARM_COUNT;
        entryLength = 0;
        timeEntry[0] = '\0';
      }
    }
    lastMenuReading = menuReading;
  }

  if (ackReading != lastAckReading && nowMs - lastButtonChange > DEBOUNCE_MS) {
    lastButtonChange = nowMs;
    if (ackReading == LOW) {
      if (alarmActive) {
        stopAlarm();
      } else if (editing) {
        saveEditedTime();
      }
    }
    lastAckReading = ackReading;
  }
}

void updateLEDs(const DateTime& now) {
  digitalWrite(RED_LED, alarmActive ? HIGH : LOW);
  digitalWrite(GREEN_LED, (!alarmActive && !editing) ? HIGH : LOW);

  byte nextSlot = 0;
  int delta = minutesUntilNext(now, nextSlot);
  digitalWrite(YELLOW_LED, (!alarmActive && delta <= 15) ? HIGH : LOW);
}

void setup() {
  pinMode(MENU_BUTTON, INPUT_PULLUP);
  pinMode(ACK_BUTTON, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  Serial.begin(9600);
  Wire.begin();

  lidServo.attach(SERVO_PIN);
  closeLid();

  if (!rtc.begin()) {
    if (display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
      display.clearDisplay();
      display.setTextColor(SSD1306_WHITE);
      display.setCursor(0, 0);
      display.println(F("RTC NOT FOUND"));
      display.println(F("Check DS3231 wiring"));
      display.display();
    }
    while (true) { delay(100); }
  }

  if (rtc.lostPower()) {
    // Sets RTC to the sketch compilation time. Set the correct time after upload if needed.
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    while (true) { delay(100); }
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(F("Medicine Reminder"));
  display.println(F("Starting..."));
  display.display();
  delay(900);
}

void loop() {
  DateTime now = rtc.now();

  handleButtons();
  handleKeypad();
  checkAlarms(now);
  updateBuzzer();
  updateLEDs(now);

  if (alarmActive) drawAlarmScreen(now);
  else if (editing) drawEditScreen();
  else drawClockScreen(now);

  delay(80); // short UI refresh; alarm timing and buzzer use millis()
}
