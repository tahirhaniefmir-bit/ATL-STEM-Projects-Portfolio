# Virtual Piano – Arduino UNO

## Project overview
This project turns an Arduino UNO into a simple five-key electronic piano. Five push buttons act as piano keys. Each button plays a different musical note through a passive piezo buzzer.

## Components
- 1 × Arduino UNO
- 5 × momentary push buttons
- 5 × 10 kΩ resistors
- 1 × passive piezo buzzer
- Breadboard and jumper wires
- USB cable / regulated 5 V supply

## Circuit connections

| Key | Arduino input | Note | Frequency |
|---|---:|---|---:|
| Button 1 | D2 | C4 | 262 Hz |
| Button 2 | D3 | D4 | 294 Hz |
| Button 3 | D4 | E4 | 330 Hz |
| Button 4 | D5 | F4 | 349 Hz |
| Button 5 | D6 | G4 | 392 Hz |
| Buzzer + | D8 | Audio output | — |
| Buzzer − | GND | Ground | — |

### Button wiring (repeat for all five buttons)
- One side of each normally-open push button connects to 5V.
- The other side connects to its Arduino input pin (D2, D3, D4, D5, or D6).
- Connect one 10 kΩ resistor from that input pin to GND (external pull-down).
- Connect all grounds together.

### Buzzer wiring
- Passive buzzer positive/signal terminal to D8.
- Buzzer negative terminal to GND.
- If the buzzer requires more current than an Arduino pin can safely provide, use a suitable transistor driver.

## How it works
1. The Arduino configures the five button inputs and buzzer output.
2. Each button input is held LOW by its 10 kΩ pull-down resistor when idle.
3. Pressing a button connects the input to 5V, making it HIGH.
4. The sketch detects the pressed key and uses `tone()` to generate its note.
5. Releasing all buttons stops the sound with `noTone()`.

Only one note is played at a time. If multiple buttons are pressed, the first key in the scan order (D2 through D6) takes priority.

## Software setup
1. Install the Arduino IDE.
2. Open `Virtual_Piano.ino`.
3. Select **Arduino UNO** and the correct serial port.
4. Upload the sketch. No external library is required.

## Customization
Edit the `notes[]` array in the sketch to change the five note frequencies. The default scale is C4, D4, E4, F4, G4.

## Testing and troubleshooting
- If a key does not play, check its button and 10 kΩ pull-down wiring.
- If a note sounds continuously, check that the input is not shorted to 5V and that its pull-down resistor reaches GND.
- If there is no sound, verify that the buzzer is a passive piezo type, check polarity and D8/GND connections.
- An active buzzer generally cannot reproduce different musical pitches; use a passive piezo buzzer for this project.

## Safety and limitations
This is a low-voltage educational prototype. Do not connect the buzzer to mains voltage. Avoid shorting 5V directly to GND. The buzzer is monophonic: it plays one note at a time and does not produce chords.
