# Hand Wash Timer – Arduino UNO

## Project overview
A touch-free hand-washing timer. An infrared (IR) sensor detects hands near the sensor, the LCD displays a 20-second countdown, and a buzzer signals when the wash period is complete.

## Hardware
- Arduino UNO
- IR obstacle/proximity sensor with digital OUT
- 16×2 LCD with I²C backpack (default address `0x27`)
- Active buzzer (or passive buzzer; `tone()` is used)
- Jumper wires and suitable USB/5 V supply

## Wiring

| Module | Module pin | Arduino UNO |
|---|---|---|
| IR sensor | VCC | 5V |
| IR sensor | GND | GND |
| IR sensor | OUT | D2 |
| Buzzer | + / signal | D8 |
| Buzzer | − / GND | GND |
| I²C LCD | VCC | 5V* |
| I²C LCD | GND | GND |
| I²C LCD | SDA | A4 |
| I²C LCD | SCL | A5 |

*Use the voltage required by your LCD backpack. Ensure all module grounds are common. Do not connect a high-current buzzer directly to an Arduino pin; use a transistor driver if its current exceeds the pin rating.*

## Operation
1. Power on the Arduino. The LCD shows the ready message.
2. When the IR sensor detects hands, the timer starts.
3. The LCD displays the remaining seconds, counting down from 20.
4. At zero, the buzzer sounds a short completion alert and the LCD displays `WASH COMPLETE`.
5. The unit rearms only after hands are removed, preventing repeated countdowns while the sensor remains triggered.

## Software setup
1. Install the Arduino IDE.
2. Install a compatible **LiquidCrystal_I2C** library through Library Manager.
3. Open `Hand_Wash_Timer.ino`, select **Arduino Uno**, choose the correct port, and upload.
4. If the LCD is blank, adjust its contrast potentiometer and check the I²C address. Common addresses are `0x27` and `0x3F`.

## Configuration
At the top of the sketch:
- `WASH_TIME_SECONDS`: wash duration (default 20 seconds).
- `IR_ACTIVE_STATE`: sensor output level when hands are detected. Most modules can be configured active LOW or active HIGH. Change this value if detection is inverted.
- `LCD_ADDRESS`: LCD I²C address.

## Calibration and testing
- Test the IR output with the hands at the intended detection distance.
- Adjust the sensor's onboard potentiometer if present.
- Confirm that the LCD countdown begins once per detection and that the completion alert sounds.
- Remove hands from the sensor to rearm the next cycle.

## Notes and limitations
- This is an educational prototype, not a medical or hygiene-compliance device.
- A 20-second timer is a commonly used hand-washing duration; follow applicable local public-health guidance.
- The design assumes a 16×2 I²C LCD. A parallel LCD needs different wiring and code.
- The sketch uses a digital IR sensor output; analog-only sensors require code changes.
