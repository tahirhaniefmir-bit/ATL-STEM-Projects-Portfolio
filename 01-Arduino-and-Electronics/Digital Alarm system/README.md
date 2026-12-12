# Digital Alarm System (Arduino UNO + RTC + Buzzer)

## 1. Project overview
This project is a simple daily digital alarm clock. An Arduino UNO reads the current time from a DS3231 real-time clock (RTC) module and sounds a buzzer when the configured alarm time is reached.

## 2. Features
- Keeps time using a DS3231 RTC module and its backup cell.
- Triggers once per day at a configurable time.
- Uses a repeating two-tone buzzer pattern.
- Prints the current time and alarm setting to the Serial Monitor.

## 3. Hardware
- Arduino UNO
- DS3231 RTC module
- Passive piezo buzzer
- Jumper wires and (optionally) a breadboard
- USB cable for programming/power
- Backup coin cell for the RTC module, if not already supplied

## 4. Wiring

| Module/component | Arduino UNO |
|---|---|
| DS3231 VCC | 5V |
| DS3231 GND | GND |
| DS3231 SDA | A4 |
| DS3231 SCL | A5 |
| Buzzer positive (+) | D8 |
| Buzzer negative (-) | GND |

Use a passive piezo buzzer for the `tone()` output in the supplied sketch. If using a higher-current buzzer, drive it through a suitable transistor driver rather than directly from an Arduino pin.

## 5. Software setup
1. Install the Arduino IDE.
2. Connect the UNO to the computer using USB.
3. In Arduino IDE, open `Digital_Alarm_System.ino`.
4. Install **RTClib by Adafruit** from Library Manager.
5. Select **Arduino UNO** and the correct serial port.
6. Set `ALARM_HOUR` and `ALARM_MINUTE` near the top of the sketch (24-hour format).
7. Upload the sketch.
8. Open Serial Monitor at **9600 baud**.

## 6. Setting the time
When the DS3231 reports that it has lost power, the sketch sets it to the date and time at which the sketch was compiled. For best results, set the computer's clock correctly before compiling and uploading. The RTC then continues keeping time using its backup cell while the Arduino is off.

If the RTC already has valid time, the sketch does not overwrite it. To force a time reset, use the RTClib `rtc.adjust(DateTime(...))` function temporarily in `setup()`, upload once, and then remove/comment out that adjustment.

## 7. Operation
The sketch checks the RTC every second. When the hour and minute match the configured alarm, the buzzer sounds in a repeating pattern. The alarm is designed to continue sounding until the Arduino is reset or power is disconnected. It will not trigger again on the same date after a normal restart once the alarm has already been handled in that running session; note that the daily trigger record is held in RAM, so resetting the board during the alarm can allow it to trigger again during that same minute.

## 8. Troubleshooting
- **RTC not detected:** Check 5V, GND, SDA (A4), and SCL (A5).
- **Wrong time:** Check the RTC backup cell and set the computer clock before uploading if the RTC has lost power.
- **No sound:** Confirm a passive buzzer is connected with correct polarity and to D8/GND.
- **Library error:** Install or update **RTClib by Adafruit**.

## 9. Limitations and safety
This is an educational prototype, not a certified clock or safety-critical alarm. The supplied sketch uses a fixed alarm time edited in the source code; it does not include buttons, a display, menu, or snooze function. Do not connect a high-current buzzer directly to an Arduino I/O pin.

## 10. License
You may modify and use this educational project for personal or academic purposes.
