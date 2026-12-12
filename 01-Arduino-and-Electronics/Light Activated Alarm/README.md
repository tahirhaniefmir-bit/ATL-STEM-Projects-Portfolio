# Light-Activated Alarm Using Arduino UNO

**Developed by Er. Tahir Insights**

## 1. Project Overview
The Light-Activated Alarm detects an increase in light intensity using an LDR (Light Dependent Resistor). When the light level rises above a preset threshold, the Arduino UNO activates a buzzer. The alarm turns off when the light level falls below the threshold.

## 2. Components Required
- Arduino UNO – 1
- LDR – 1
- 10 kΩ resistor – 1
- Buzzer (active type recommended) – 1
- Breadboard and jumper wires
- USB cable / suitable 5 V supply

## 3. Connections

| Component | Connection |
|---|---|
| LDR first leg | 5V |
| LDR second leg | A0 and one end of 10 kΩ resistor |
| 10 kΩ resistor other end | GND |
| Buzzer positive (+) | Digital pin 8 |
| Buzzer negative (−) | GND |
| Arduino | USB / 5 V supply |

The LDR and 10 kΩ resistor form a voltage divider. With the LDR connected to 5V and the resistor connected to GND, the A0 reading normally increases as light intensity increases.

## 4. Working Principle
1. The LDR's resistance changes with the amount of light falling on it.
2. The Arduino reads the voltage-divider output through analog pin A0.
3. The measured value is compared with a threshold value.
4. If the reading is higher than the threshold, the buzzer turns ON.
5. If the reading is at or below the threshold, the buzzer turns OFF.

## 5. Calibration
The default threshold in the sketch is **600** (on a 0–1023 scale). Open the Arduino Serial Monitor at **9600 baud** and observe the readings in the normal lighting and bright-light conditions. Change `LIGHT_THRESHOLD` in the sketch to suit your environment.

## 6. Uploading the Code
1. Connect the Arduino UNO to your computer.
2. Open `Light_Activated_Alarm.ino` in the Arduino IDE.
3. Select **Tools → Board → Arduino UNO**.
4. Select the correct COM port.
5. Upload the sketch.
6. Open Serial Monitor at 9600 baud to view the LDR reading and alarm status.

## 7. Important Notes
- This wiring and sketch assume an **active buzzer** that can be switched using a digital output.
- If you have a passive buzzer, replace `digitalWrite(BUZZER_PIN, HIGH)` with `tone(BUZZER_PIN, 2000)` and replace the OFF command with `noTone(BUZZER_PIN)`.
- Do not connect a high-current buzzer directly to an Arduino pin. Use a suitable transistor driver and common ground if the buzzer current exceeds the pin's safe capability.
- Avoid shorting 5V and GND.

## 8. Applications
- Light-triggered security alert
- Cupboard or drawer opening alert
- Light-sensitive entry notification
- Basic electronics and sensor-learning demonstrations
