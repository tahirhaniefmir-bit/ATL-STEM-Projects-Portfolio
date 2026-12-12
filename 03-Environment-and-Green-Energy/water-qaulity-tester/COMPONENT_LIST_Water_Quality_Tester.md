# Component List – Water Quality Tester

| No. | Component | Quantity |
|---:|---|---:|
| 1 | Arduino Uno | 1 |
| 2 | Turbidity Sensor Module | 1 |
| 3 | Analog-Output Metal-Sensor Module | 1 |
| 4 | DHT11 Temperature and Humidity Sensor | 1 |
| 5 | 0.96-inch 128 × 64 I2C OLED Display (SSD1306-compatible) | 1 |
| 6 | Breadboard or Prototype PCB | 1 |
| 7 | Jumper Wires | As required |
| 8 | USB Cable for Arduino Uno | 1 |
| 9 | Regulated Power Supply (as required by modules) | 1 |
| 10 | Water sample containers | As required |

## Notes

- The exact metal-sensor model is not specified. Select a module with an analog output compatible with the Arduino Uno and suitable documentation for the target metal or ion.
- Confirm the operating voltage and output-voltage range of every sensor module before wiring.
- The DHT11 measures ambient air temperature and humidity, not water temperature.
- The OLED used by the sketch should be a 128 × 64 SSD1306-compatible I2C display. The sketch uses I2C address `0x3C`.
- A breadboard is optional if the circuit is assembled on a prototype PCB.
