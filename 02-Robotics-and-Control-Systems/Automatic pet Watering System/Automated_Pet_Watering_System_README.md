# Automated Pet Watering System

## 1. Project Overview
The Automated Pet Watering System uses an Arduino Uno and a real-time clock (RTC) module to operate a small DC water pump at preset times. A relay switches the pump's separate power supply, and tubing carries water from a container to the pet's drinking bowl.

This project is a timed water-dispensing demonstration. It does not detect the water level in the bowl or guarantee that water is available.

## 2. Objectives
- Dispense water automatically at programmed times.
- Use an RTC module to keep time.
- Switch a DC pump through a relay module.
- Make watering duration and schedule easy to adjust.

## 3. Components Required

| No. | Component | Quantity |
|---:|---|---:|
| 1 | Arduino Uno | 1 |
| 2 | DS3231 RTC module (or compatible I2C RTC supported by the sketch) | 1 |
| 3 | 5 V relay module | 1 |
| 4 | Low-voltage DC water pump | 1 |
| 5 | Separate DC pump power supply, matched to pump rating | 1 |
| 6 | Water tubing compatible with pump outlet | As required |
| 7 | Water container/reservoir | 1 |
| 8 | Pet water bowl | 1 |
| 9 | Jumper wires | As required |

## 4. Circuit Connections

### RTC module (DS3231)
- VCC → Arduino 5V (only if the RTC breakout supports 5V; otherwise use its specified voltage)
- GND → Arduino GND
- SDA → Arduino A4
- SCL → Arduino A5

### Relay module
- VCC → Arduino 5V (for a 5V relay module)
- GND → Arduino GND
- IN → Arduino D7

### Pump power circuit
- External pump supply positive (+) → Relay COM
- Relay NO → Pump positive (+)
- Pump negative (−) → External pump supply negative (−)

The relay switches the pump's separate supply. Do not connect the pump directly to an Arduino pin or attempt to power it from the Uno's 5V output. The pump supply voltage and current must match the pump's rating.

## 5. Working Principle
1. The RTC module provides the current time to the Arduino.
2. The Arduino checks the time against the programmed watering schedule.
3. When a scheduled time is reached, the Arduino activates the relay.
4. The relay connects the pump to its separate power supply.
5. The pump draws water from the container and sends it through the tubing to the bowl.
6. After the programmed duration, the Arduino switches the relay off and the pump stops.

## 6. Default Program Settings
The supplied Arduino sketch uses:
- Watering times: 08:00 and 18:00 (24-hour clock)
- Pump run duration: 10 seconds
- Relay control pin: D7
- DS3231 I2C connections: SDA A4, SCL A5

Edit `WATERING_TIMES` and `WATERING_DURATION_MS` in the `.ino` file to suit the demonstration. Adjust the duration only after checking the actual pump flow and bowl capacity.

## 7. Required Arduino Library
Install **RTClib by Adafruit** using Arduino IDE → Library Manager. The sketch uses the built-in `Wire` library as well.

## 8. RTC Setup
The sketch sets the RTC to the sketch compilation date/time only if the RTC reports that it lost power. For initial setup, upload the sketch and check the Serial Monitor at 9600 baud. If the RTC time needs correction, temporarily add `rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));` in `setup()`, upload, then comment that line out and upload again. The RTC should then keep time using its backup cell.

## 9. Testing Procedure
1. Keep all electronics dry and place the water container and bowl securely.
2. Confirm the pump's voltage and current rating and use a matching external supply.
3. Test the relay without water first, confirming that it switches only at the intended time.
4. Prime the pump/tubing if required by the pump manufacturer.
5. Run a short watering test and measure the amount delivered.
6. Adjust the schedule and pump duration to avoid overflowing the bowl.
7. Check that the pump stops after each run and that the RTC retains time after power is removed.

## 10. Safety and Limitations
- Keep Arduino, RTC, relay contacts, connectors, and power supply protected from splashes and condensation. Place electronics above and away from the reservoir and bowl.
- Use only a low-voltage DC pump and a suitable isolated, regulated supply for a school demonstration. Do not work with exposed mains wiring.
- Never allow the pump to run dry unless it is rated for dry running.
- Secure tubing to prevent leaks, siphoning, or accidental movement.
- Supervise the system and provide a separate reliable water source for the pet. A timed pump can fail, run out of water, or dispense too much.
- This design has no water-level sensor, leak detector, or bowl-overflow sensor.

## 11. Applications
- Scheduled pet water dispensing demonstrations
- Small plant-watering prototypes (with suitable changes)
- Timed liquid dispensing experiments
- Arduino and automation exhibitions

## 12. Conclusion
The project demonstrates scheduled water dispensing using an Arduino Uno, RTC module, relay, and DC pump. The RTC provides timing, the Arduino controls the relay, and the pump moves water through tubing from a reservoir to a bowl.
