# LED Dice using Arduino UNO and MAX7219 8×8 LED Matrix

## Project Overview
This project simulates a six-sided dice using an Arduino UNO, a MAX7219-driven 8×8 LED matrix, and a push button. Pressing the button generates a random number from 1 to 6 and displays the corresponding dice face on the matrix.

## Components
- Arduino UNO
- MAX7219 8×8 LED matrix module
- Momentary push button
- Jumper wires
- USB cable or suitable 5 V power source

## Connections

| MAX7219 module | Arduino UNO |
|---|---|
| VCC | 5V |
| GND | GND |
| DIN | D11 |
| CS / LOAD | D10 |
| CLK | D13 |

| Push button terminal | Arduino UNO |
|---|---|
| One terminal | D2 |
| Other terminal | GND |

The sketch uses `INPUT_PULLUP`, so no external pull-up resistor is required. The button reads LOW when pressed.

## Required Arduino Library
Install **LedControl** using Arduino IDE Library Manager:
1. Open **Sketch → Include Library → Manage Libraries**.
2. Search for `LedControl`.
3. Install the LedControl library.

## How It Works
1. The matrix is initialized and cleared.
2. The Arduino waits for a button press.
3. A simple debounce delay filters switch bounce.
4. A random value from 1 to 6 is selected.
5. The matching dice-face pattern is drawn on the 8×8 matrix.
6. The display remains until the next button press.

## Upload Instructions
1. Connect the MAX7219 module and push button as shown above.
2. Install the LedControl library.
3. Open `LED_Dice.ino` in Arduino IDE.
4. Select **Tools → Board → Arduino UNO** and the correct port.
5. Upload the sketch.
6. Press the button to roll the dice.

## Notes and Troubleshooting
- Check that VCC is connected to 5V and GND to GND.
- Confirm DIN, CS, and CLK are connected to the matching pins in the sketch.
- If the display is blank, check module orientation, power, and wiring.
- Some MAX7219 modules have different connector labels; follow the labels printed on your module.
- This project uses a single MAX7219 8×8 module.

## Source
The Arduino sketch is provided as `LED_Dice.ino`.
