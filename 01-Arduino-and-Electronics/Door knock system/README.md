# Door Knock Sensor using Arduino UNO, SW-420 Vibration Sensor and Buzzer

## 1. Project Overview
This project detects knocks or vibrations using an SW-420 vibration sensor module. When the sensor detects a vibration above its adjustable threshold, the Arduino UNO activates a buzzer briefly to provide an audible alert.

## 2. Components Required
- Arduino UNO
- SW-420 vibration sensor module
- Active buzzer (5 V compatible)
- Jumper wires
- USB cable or suitable regulated 5 V power source

## 3. Circuit Connections

| Component pin | Arduino UNO |
|---|---|
| SW-420 VCC | 5V |
| SW-420 GND | GND |
| SW-420 DO | D2 |
| Buzzer positive (+) | D8 |
| Buzzer negative (−) | GND |

This sketch assumes the SW-420 module's digital output (DO) goes LOW when vibration is detected. Many SW-420 modules behave this way, but check your module: if its output goes HIGH on a knock, change `SENSOR_ACTIVE_STATE` from `LOW` to `HIGH` in the sketch.

Use a 5 V active buzzer whose current draw is within the Arduino pin's safe output limit. For a higher-current buzzer, use a transistor driver and suitable external supply rather than powering it directly from D8.

## 4. Software Requirements
- Arduino IDE
- No external Arduino library is required.

## 5. Working Principle
1. The Arduino configures D2 as the sensor input and D8 as the buzzer output.
2. The SW-420 module monitors vibration using its onboard sensing circuit and adjustable potentiometer.
3. When a knock is detected, the digital output changes to its active state.
4. The Arduino sounds the buzzer for a short duration.
5. A cooldown interval prevents repeated alerts from one vibration event.

## 6. Calibration
Turn the small potentiometer on the SW-420 module to adjust sensitivity. Test with gentle and firm knocks and adjust until the sensor responds reliably without triggering continuously from background vibration. The onboard indicator LED (if present) can help show sensor activity.

## 7. Upload Instructions
1. Connect the SW-420 and buzzer as shown in the connection table.
2. Open `Door_Knock_Sensor.ino` in Arduino IDE.
3. Select **Tools → Board → Arduino UNO**.
4. Select the correct serial port.
5. Upload the sketch.
6. Tap the sensor or the surface it is attached to and check that the buzzer sounds.

## 8. Troubleshooting
- **Buzzer does not sound:** Check buzzer polarity, GND connection, pin D8, and whether the buzzer is an active type.
- **Sensor triggers continuously:** Adjust the SW-420 potentiometer and secure the sensor to a stable surface.
- **No detection:** Verify VCC, GND, and DO wiring. Try changing `SENSOR_ACTIVE_STATE` to `HIGH` if your module's output polarity differs.
- **Repeated alerts:** Increase `COOLDOWN_MS` in the sketch.

## 9. Limitations and Safety
This is a simple vibration-triggered alert, not a calibrated acoustic knock detector. It may respond to other impacts or movement. Do not connect a high-current buzzer directly to an Arduino I/O pin; use a transistor driver when required.

## 10. Source Code
The Arduino source is provided in `Door_Knock_Sensor.ino`.
