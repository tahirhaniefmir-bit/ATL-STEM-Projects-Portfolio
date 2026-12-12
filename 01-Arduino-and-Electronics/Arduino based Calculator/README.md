# Arduino-Powered Calculator

A basic calculator built with an **Arduino UNO**, a **4×4 matrix keypad**, and a **16×2 I²C LCD**.

## Features
- Addition (`A`), subtraction (`B`), multiplication (`C`), and division (`D`)
- Decimal number entry
- Clear/reset with `*`
- Calculate with `#`
- Division-by-zero handling

## Hardware
- Arduino UNO
- 4×4 matrix keypad
- 16×2 LCD with I²C backpack (default I²C address: `0x27`)
- Jumper wires and USB cable

## Wiring

### 4×4 keypad
| Keypad pin | Arduino UNO pin |
|---|---|
| R1 | D9 |
| R2 | D8 |
| R3 | D7 |
| R4 | D6 |
| C1 | D5 |
| C2 | D4 |
| C3 | D3 |
| C4 | D2 |

### I²C LCD
| LCD pin | Arduino UNO pin |
|---|---|
| VCC | 5V |
| GND | GND |
| SDA | A4 |
| SCL | A5 |

> The keypad pin order can differ by manufacturer. Check the labels or datasheet before wiring.
> If the LCD stays blank, verify its I²C address (commonly `0x27` or `0x3F`) and adjust `LCD_ADDRESS` in the sketch.

## Keypad layout

| 1 | 2 | 3 | A (+) |
|---|---|---|---|
| 4 | 5 | 6 | B (−) |
| 7 | 8 | 9 | C (×) |
| * (Clear) | 0 | # (=) | D (÷) |

## Software setup
1. Install the **Keypad** library (by Mark Stanley and Alexander Brevig) from Arduino IDE Library Manager.
2. Install a compatible **LiquidCrystal_I2C** library from Library Manager.
3. Open `Arduino_Calculator.ino` in Arduino IDE.
4. Select **Arduino UNO** and the correct serial/COM port.
5. Verify and upload the sketch.

## Operation
1. Enter the first number.
2. Press A, B, C, or D to select an operation.
3. Enter the second number.
4. Press `#` to calculate.
5. Press `*` to clear and start another calculation.

The result is shown on the LCD. The sketch supports one binary operation per calculation.

## Troubleshooting
- **No LCD text:** check 5V/GND, SDA=A4, SCL=A5, contrast potentiometer, and I²C address.
- **Wrong keypad characters:** check row/column wiring and the keypad's pin order.
- **Compilation error for LCD library:** install a `LiquidCrystal_I2C` library compatible with the include/API used by the sketch.
- **Unexpected values:** enter a valid number on each side of the operator; use `*` to reset.

## Notes
This project uses a 16×2 I²C LCD. A parallel (non-I²C) LCD requires different wiring and a different LCD library/constructor. Use the included component spreadsheet as a bill of materials.
