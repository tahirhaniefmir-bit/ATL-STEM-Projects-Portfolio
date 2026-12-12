# Smart Alarm Clock Using Arduino UNO

## Project Overview
This Smart Alarm Clock uses an Arduino UNO, DS3231 RTC module, DHT11 temperature and humidity sensor, LDR light sensor, buzzer, and a 16x2 I2C LCD.

The clock displays the current time, temperature, and humidity. The LDR measures the surrounding light level, and the buzzer sounds when the programmed alarm time is reached.

## Features
- Accurate timekeeping using the DS3231 RTC module.
- Displays time, temperature, and humidity on a 16x2 I2C LCD.
- Reads ambient light using an LDR.
- Sounds a buzzer at the programmed alarm time.
- Alarm time can be changed in the Arduino source code.

## Components
- Arduino UNO
- DS3231 RTC module
- DHT11 sensor
- LDR (photoresistor)
- 10 kΩ resistor for the LDR voltage divider
- Active buzzer
- 16x2 LCD with I2C backpack
- Breadboard and jumper wires
- USB cable / suitable 5 V supply

## Wiring

| Component | Pin | Arduino UNO |
|---|---|---|
| DS3231 | VCC | 5V (if your breakout supports 5V) |
| DS3231 | GND | GND |
| DS3231 | SDA | A4 |
| DS3231 | SCL | A5 |
| DHT11 module | VCC | 5V |
| DHT11 module | GND | GND |
| DHT11 module | DATA | D2 |
| LDR divider midpoint | Signal | A0 |
| Buzzer (+) | Signal | D8 |
| Buzzer (-) | GND | GND |
| I2C LCD | VCC | 5V |
| I2C LCD | GND | GND |
| I2C LCD | SDA | A4 |
| I2C LCD | SCL | A5 |

### LDR voltage divider
Connect 5V to one LDR leg. Connect the other LDR leg to A0 and to one side of a 10 kΩ resistor. Connect the other side of the 10 kΩ resistor to GND. With this arrangement, the analog reading generally increases as the light gets brighter.

## Required Arduino Libraries
Install these libraries from the Arduino IDE Library Manager:
- RTClib by Adafruit
- DHT sensor library by Adafruit
- Adafruit Unified Sensor
- LiquidCrystal_I2C (a compatible library for your LCD backpack)

## Alarm Configuration
Open `Smart_Alarm_Clock.ino` and change `ALARM_HOUR` and `ALARM_MINUTE` to the required time. The example is set to 07:00. The buzzer sounds for approximately 30 seconds when the clock reaches the alarm minute. It will not repeatedly trigger during that same minute.

## Important Setup Notes
1. Install the required libraries.
2. Wire the modules with the power disconnected.
3. Upload the sketch.
4. Set the RTC time once. In the code, uncomment `rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));`, upload once, then comment it again and upload again. Leaving it uncommented resets the RTC to the sketch compile time on every reset.
5. If the LCD is blank, check its I2C address. Common addresses are `0x27` and `0x3F`; change `LCD_ADDRESS` in the sketch if needed.
6. The DHT11 can be a 3-pin module or a bare 4-pin sensor. A bare sensor generally needs a 10 kΩ pull-up resistor from DATA to VCC.

## Working Principle
The DS3231 provides the current time. The Arduino reads the RTC, DHT11, and LDR, then updates the LCD. When the RTC hour and minute match the configured alarm time, the Arduino activates the buzzer for the alarm duration.

## Limitations
- This version uses a fixed alarm time in the source code; it has no buttons for setting the alarm.
- The LDR reading is displayed as a raw analog value and is not a calibrated lux measurement.
- The DHT11 is suitable for basic room monitoring, not precision environmental measurement.

## Safety
Use only low-voltage DC/USB power for this prototype. Do not connect mains AC wiring to the Arduino or breadboard.
