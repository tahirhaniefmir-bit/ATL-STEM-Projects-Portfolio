# Arduino UNO Step Counter (MPU6050 + I2C LCD)

## Project overview
This project counts walking steps using an MPU6050 accelerometer/gyroscope module and displays the count on a 16×2 I2C LCD. An Arduino UNO reads acceleration over I²C, estimates the acceleration magnitude, removes the slow-changing gravity component with a moving baseline, and detects repeated peaks as steps.

## Hardware
- Arduino UNO
- MPU6050 module (GY-521 or equivalent)
- 16×2 LCD with I²C backpack (commonly PCF8574)
- Jumper wires
- USB cable / suitable 5 V supply

## Wiring

| Module pin | Arduino UNO |
|---|---|
| MPU6050 VCC | 5V (for common GY-521 breakout; check your board) |
| MPU6050 GND | GND |
| MPU6050 SDA | A4 |
| MPU6050 SCL | A5 |
| LCD VCC | 5V (for common I²C backpack) |
| LCD GND | GND |
| LCD SDA | A4 |
| LCD SCL | A5 |

Both modules share the UNO's I²C bus. Keep all grounds common. The MPU6050 chip itself is a 3.3 V device; use a breakout board with regulator/level shifting suitable for 5 V UNO wiring. If your module is not 5 V tolerant, use a proper level shifter and 3.3 V supply.

## Arduino IDE setup
1. Select **Arduino UNO** under Tools → Board.
2. Install the **LiquidCrystal_I2C** library compatible with your LCD backpack.
3. Open `Step_Counter.ino` and upload it.
4. If the LCD stays blank, adjust `LCD_ADDRESS` (often `0x27` or `0x3F`) and the contrast potentiometer on the backpack.

The sketch communicates directly with the MPU6050 registers using the Arduino `Wire` library, so no separate MPU6050 library is required.

## How it works
- The MPU6050 is configured for ±2 g acceleration.
- The sketch calculates the 3-axis acceleration magnitude.
- A slowly updated baseline is subtracted to emphasize motion.
- A step is counted when the motion signal crosses a threshold and enough time has passed since the previous step.
- The LCD shows the total step count and a simple activity status.

## Tuning
Walking styles, sensor mounting, and enclosure orientation affect sensitivity. If it misses steps, lower `STEP_THRESHOLD_G` slightly (for example, 0.12). If it counts false steps, raise it (for example, 0.22) or increase `STEP_COOLDOWN_MS`. Test while wearing or carrying the sensor in a consistent position.

## Notes and limitations
This is an educational prototype, not a medical or fitness-grade pedometer. The threshold-based algorithm can miscount during vehicle motion, shaking, running, or unusual sensor placement. The LCD I²C address and library variant may differ between modules.
