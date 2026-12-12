# Digital Dice – Arduino UNO

## Project overview
This project is an electronic dice using an Arduino UNO, one push button, six LEDs, and six 220 Ω current-limiting resistors. Pressing the button generates a random dice value from 1 to 6. The LEDs show the result by lighting the same number of LEDs (a count-style display).

## Components
- 1 × Arduino UNO
- 1 × normally-open momentary push button
- 6 × LEDs
- 6 × 220 Ω resistors
- Breadboard and jumper wires
- USB cable / regulated 5 V supply

## Circuit connections

| Component | Arduino connection |
|---|---|
| Push button terminal 1 | D8 |
| Push button terminal 2 | GND |
| LED 1 anode (+) through 220 Ω | D2 |
| LED 2 anode (+) through 220 Ω | D3 |
| LED 3 anode (+) through 220 Ω | D4 |
| LED 4 anode (+) through 220 Ω | D5 |
| LED 5 anode (+) through 220 Ω | D6 |
| LED 6 anode (+) through 220 Ω | D7 |
| All LED cathodes (−) | GND |

Each LED must have its own 220 Ω resistor in series. The LED anode is usually the longer leg; the cathode is usually the shorter leg/flat side. The sketch uses the Arduino's internal pull-up resistor for the button, so the button connects between D8 and GND (no external button resistor is required).

## How it works
1. On startup, all six LEDs are off.
2. The Arduino waits for the button to be pressed.
3. A debounced button press generates a pseudo-random integer from 1 to 6.
4. The LEDs illuminate in count-style: a result of 1 lights LED 1; a result of 4 lights LEDs 1–4; a result of 6 lights all six LEDs.
5. The displayed result remains until the next valid button press.

## Software setup
1. Install the Arduino IDE.
2. Open `Digital_Dice.ino`.
3. Select **Arduino UNO** and the correct serial port.
4. Upload the sketch. No external library is required.

## Customization
- Change `buttonPin` or the `ledPins[]` array if you use different Arduino pins.
- The display is count-style rather than conventional dice-pip artwork: the number of illuminated LEDs equals the dice result.

## Testing and troubleshooting
- Button does not roll: check that it connects D8 to GND when pressed.
- LEDs do not light: check LED polarity, resistor placement, pin mapping, and common GND.
- LEDs are dim: verify the resistor value and wiring; do not remove the current-limiting resistors.
- Random values may repeat; that is normal for a dice.

## Safety and limitations
Use one 220 Ω resistor in series with each LED. Do not connect LEDs directly to Arduino pins without current-limiting resistors. This is an educational prototype; the Arduino's `random()` function is pseudo-random and suitable for a simple electronic dice, not security or gambling applications.
