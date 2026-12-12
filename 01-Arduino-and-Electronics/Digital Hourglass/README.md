# Digital Hourglass --- Arduino UNO

An electronic hourglass using an Arduino UNO, a MAX7219 8×8 LED matrix
and a push button. The matrix illustrates sand moving from an upper
chamber to a lower chamber over a configurable duration.

## Components

-   Arduino UNO
-   MAX7219 8×8 LED matrix module
-   Momentary push button
-   Jumper wires and optional breadboard
-   USB cable / regulated 5 V supply

## Wiring / pinout

  MAX7219 module pin   Arduino UNO
  -------------------- -------------
  VCC                  5V
  GND                  GND
  DIN                  D11
  CS / LOAD            D10
  CLK                  D13

  Push button terminal   Arduino UNO
  ---------------------- -------------
  One terminal           D2
  Other terminal         GND

The sketch uses `INPUT_PULLUP`; the button reads HIGH when released and
LOW when pressed. No external pull-up resistor is required. Check the
labels on your MAX7219 module before wiring.

## Software

-   Arduino IDE
-   `LedControl` library (install through Library Manager)

## Operation

1.  Power the circuit; the matrix displays a ready hourglass.
2.  Press the button to start the timer.
3.  The upper chamber progressively empties while the lower chamber
    fills.
4.  At the end, the matrix displays a completion pattern.
5.  Press again to restart.

The default duration is 60 seconds for testing. For one hour, set
`HOURGLASS_DURATION_MS` to `60UL * 60UL * 1000UL`.

## Build and upload

1.  Wire the MAX7219 and button using the tables above.
2.  Install LedControl.
3.  Open `Digital_Hourglass.ino`, select Arduino UNO and the correct
    port.
4.  Upload and press the button to test.

## Troubleshooting

  Issue                   Checks
  ----------------------- ---------------------------------------------------
  Matrix blank            Check 5V/GND, module orientation, DIN/CS/CLK.
  Garbled pixels          Confirm module pin labels and secure connections.
  Button unresponsive     Check D2-to-GND wiring and INPUT_PULLUP.
  Duration incorrect      Check `HOURGLASS_DURATION_MS`.
  Brightness unsuitable   Adjust `setIntensity()` from 0 to 15.

## Notes

This is a visual timer, not a precision timekeeping instrument. The
timer restarts after power loss/reset; the animation is illustrative
rather than a physical simulation of grains.
