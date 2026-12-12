# Interactive LED Game – Dot Collector

**Platform:** Arduino UNO  
**Display:** 8×8 LED Matrix with MAX7219 driver  
**Inputs:** Four push buttons (Up, Down, Left, Right)  
**Developer:** Er. Tahir

## Project overview
Dot Collector is a simple interactive game built with an Arduino UNO and an 8×8 MAX7219 LED matrix. The player controls a pixel using four push buttons and tries to reach the target pixel. Each collection increases the score. The player wraps around the matrix edges.

## Components
- Arduino UNO – 1
- 8×8 LED Matrix module with MAX7219 driver – 1
- Momentary push buttons – 4
- Jumper wires – as required
- Breadboard – 1
- USB cable / suitable 5 V supply – 1
- Optional passive buzzer – 1 (D6; may be omitted)

## Circuit connections

| Module / button | Arduino UNO |
|---|---|
| MAX7219 DIN | D11 |
| MAX7219 CLK | D13 |
| MAX7219 CS / LOAD | D10 |
| MAX7219 VCC | 5V |
| MAX7219 GND | GND |
| UP button | D2 to GND |
| DOWN button | D3 to GND |
| LEFT button | D4 to GND |
| RIGHT button | D5 to GND |
| Optional buzzer + | D6 |
| Optional buzzer − | GND |

Each button is wired between its Arduino input pin and GND. The sketch enables `INPUT_PULLUP`, so a pressed button reads LOW. The buzzer is optional; remove or ignore the buzzer connection if not used.

## Required software
1. Install the Arduino IDE.
2. Open `Interactive_LED_Game.ino`.
3. In Library Manager, install **LedControl**.
4. Select **Arduino UNO** and the correct port.
5. Upload the sketch.
6. Open Serial Monitor at **9600 baud** to view the score.

## How to play
1. The player pixel and target pixel appear on the matrix.
2. Press Up, Down, Left, or Right to move the player.
3. Reach the target pixel to score one point.
4. The target moves to a new random location after collection.
5. The player wraps around the edges of the 8×8 display.

## Customization
- Change `MOVE_INTERVAL` to adjust movement speed.
- Change `matrix.setIntensity(0, 5)` to set brightness from 0 to 15.
- Change the pin constants if your wiring is different.

## Notes and troubleshooting
- This sketch is written for a **MAX7219-based** 8×8 matrix module. A bare 8×8 matrix without a driver needs a different circuit and code.
- Check that DIN, CLK, and CS are connected to the matching pins.
- Confirm the LedControl library is installed.
- If the display stays blank, verify 5 V and GND, module orientation, and wiring.
- If a button behaves continuously as pressed, check that it is wired between the assigned input and GND.

## Learning outcomes
This project demonstrates digital input handling, pull-up resistors, LED matrix control, random number generation, collision detection, score tracking, and basic game logic.
