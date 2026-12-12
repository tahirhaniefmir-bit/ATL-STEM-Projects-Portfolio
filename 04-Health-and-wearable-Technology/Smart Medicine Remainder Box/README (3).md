# Smart Medicine Reminder Box

An Arduino Nano-based medicine reminder box using a DS3231 real-time clock (RTC), 0.96-inch I²C OLED, 4×4 keypad, two push buttons, three status LEDs, buzzer, and servo-operated lid.

## Main functions

- Continuously displays current time and date on the OLED.
- Shows the next scheduled reminder.
- Starts an audible alarm and opens the lid at scheduled times.
- Uses red, yellow, and green LEDs for alarm, upcoming reminder, and normal status.
- Supports six daily reminder times, initially set to 08:00, 11:00, 13:30, 16:00, 20:00, and 22:00.
- Lets the user edit reminder times using the keypad and MENU/ACK buttons.
- Automatically closes the lid after 30 seconds; pressing ACK silences the buzzer and closes the lid sooner.

> **Medical and safety note:** This is a reminder prototype, not a medication dispenser or medical device. It does not verify that a dose was taken, identify medicine, or determine a safe dosage. A caregiver/user must load and verify medicines and schedules. Confirm medication instructions with a qualified healthcare professional. Keep the box secure from children and pets.

## Hardware

- Arduino Nano (5 V ATmega328P version)
- DS3231 RTC module with backup coin cell
- 0.96-inch SSD1306 I²C OLED, usually 128×64
- 4×4 matrix keypad
- Two normally-open push buttons: MENU and ACK
- Red, yellow, green LEDs and three 220 Ω resistors
- Active buzzer (use a transistor driver if its current exceeds safe GPIO limits)
- SG90-compatible servo (external regulated 5 V supply recommended)
- Breadboard, jumper wires, medicine-box enclosure and lid linkage

## Pin connections

| Module | Pin | Arduino Nano |
|---|---|---|
| DS3231 RTC | VCC | 5V (if module supports 5V) |
| DS3231 RTC | GND | GND |
| DS3231 RTC | SDA | A4 |
| DS3231 RTC | SCL | A5 |
| OLED SSD1306 | VCC | Module-rated supply |
| OLED SSD1306 | GND | GND |
| OLED SSD1306 | SDA | A4 |
| OLED SSD1306 | SCL | A5 |
| Keypad rows R1–R4 | R1,R2,R3,R4 | D4,D5,D6,D7 |
| Keypad columns C1–C4 | C1,C2,C3,C4 | D8,D9,D10,D11 |
| MENU button | one side | D2 |
| MENU button | other side | GND |
| ACK button | one side | D3 |
| ACK button | other side | GND |
| Servo signal | signal | D12 |
| Buzzer | signal | A3 |
| Red LED | anode through 220 Ω | A0 |
| Yellow LED | anode through 220 Ω | A1 |
| Green LED | anode through 220 Ω | A2 |

LED cathodes connect to GND. The buttons use the Nano's internal pull-up resistors, so each button connects between its input pin and GND. DS3231 and OLED share the I²C bus on A4/A5. Verify the OLED and RTC breakout supply ratings.

**Servo power:** Do not assume the Nano 5V pin can supply servo startup/stall current. Use a separate regulated 5 V supply sized for the servo, connect its ground to Arduino GND, and connect only the servo signal to D12. Do not connect two 5 V sources together unless the supply design explicitly allows it.

## User interface

### Normal mode
The OLED continuously shows the current 12-hour time, date, and next reminder.

### Edit mode
1. Press MENU (D2), or press keypad `A`, to enter edit mode.
2. The first reminder slot is selected. Press MENU or keypad `A` to cycle through the six slots.
3. Enter four digits in 24-hour `HHMM` format. Example: `0730` means 7:30 AM; `2030` means 8:30 PM.
4. Press `#` or the ACK button to save. Valid hours are 00–23 and minutes 00–59.
5. Press `*` to clear the current digit entry.
6. The OLED shows the selected slot, its current time, and the digits being entered.

The two buttons are:
- **MENU:** enter edit mode / move to next reminder slot.
- **ACK:** silence an active reminder and close the lid; in edit mode, save the entered time.

The keypad's `A` key also enters edit mode or advances to the next slot. `#` saves and `*` clears the entry.

## Default reminder schedule

| Slot | Time | Label |
|---:|---|---|
| 1 | 08:00 AM | Morning |
| 2 | 11:00 AM | Late morning |
| 3 | 01:30 PM | Afternoon |
| 4 | 04:00 PM | Evening |
| 5 | 08:00 PM | Night |
| 6 | 10:00 PM | Bedtime |

Times are stored in RAM and return to defaults after a power reset. For permanent custom schedules, add EEPROM or external non-volatile storage.

## Libraries and setup

Install these libraries using Arduino IDE Library Manager:
- RTClib by Adafruit
- Adafruit GFX Library
- Adafruit SSD1306
- Keypad
- Servo (normally included with the Arduino AVR core)

Select **Arduino Nano** and the correct processor/bootloader option for your board. Upload the sketch. The sketch initializes the DS3231 to the compile time only if `rtc.lostPower()` is true. To set the clock manually, temporarily add `rtc.adjust(DateTime(2026, 12, 11, 8, 0, 0));` after `rtc.begin()` and upload once; then remove/comment that line and upload again. Replace the example date/time with the actual local date/time.

## Firmware

The complete Arduino sketch is in `Smart_Medicine_Reminder_Box.ino` and is also reproduced below.

```cpp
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

```

## Operating sequence

1. The RTC provides date/time to the Nano.
2. The Nano updates the OLED with the current time and next reminder.
3. At a scheduled minute, the red LED turns on, the buzzer beeps intermittently, and the servo opens the lid.
4. The user presses ACK to silence the alarm and close the lid, or the lid closes automatically after 30 seconds.
5. The yellow LED indicates that the next reminder is within 15 minutes; the green LED indicates normal idle operation.

## Important implementation notes

- The six alarms are checked once per minute and are guarded against repeat triggering on the same date.
- Custom alarm times are held in RAM only in this version. Use EEPROM storage if settings must survive power loss.
- The servo angles (0° closed, 90° open) may need mechanical adjustment.
- The OLED address is commonly 0x3C; some modules use 0x3D.
- A small 80 ms delay is used for display refresh. The buzzer and auto-close timing use `millis()`.

## Testing checklist

- Confirm RTC time/date and OLED display.
- Test each keypad key and verify the OLED edit screen.
- Set a test reminder one or two minutes ahead.
- Verify red LED, buzzer, and lid opening.
- Press ACK and verify buzzer stops and lid closes.
- Test automatic closing after 30 seconds.
- Verify yellow LED when the next reminder is within 15 minutes.

## Future improvements

- Save custom schedules in EEPROM or FRAM.
- Add a low-battery indicator and backup power.
- Add a dose-taken confirmation sensor or compartment switch.
- Add multiple compartments and independent servo mechanisms.
- Add caregiver notification connectivity, with appropriate privacy and security protections.
