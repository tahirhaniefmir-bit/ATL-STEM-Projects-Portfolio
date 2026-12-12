# Temperature Monitor System using Arduino Nano, OLED and DHT11

## 1. Project Overview
This project measures temperature and relative humidity using a DHT11 sensor and displays the readings on an I2C OLED screen. An Arduino Nano reads the sensor and updates the display periodically.

## 2. Components Required
- Arduino Nano (ATmega328P, 5 V version recommended)
- DHT11 temperature and humidity sensor (module or bare sensor)
- 0.96-inch I2C OLED display, SSD1306 controller, commonly 128×64 pixels
- Jumper wires
- USB cable / suitable regulated power supply

## 3. Wiring Connections

### DHT11 sensor
| DHT11 pin | Arduino Nano |
|---|---|
| VCC | 5V |
| GND | GND |
| DATA | D2 |

If using a bare four-pin DHT11 rather than a breakout module, add a 4.7 kΩ–10 kΩ pull-up resistor between DATA and VCC unless the sensor board already includes one. Follow the pinout printed on your particular sensor.

### I2C OLED (SSD1306)
| OLED pin | Arduino Nano |
|---|---|
| VCC | 5V only if the module supports 5 V; otherwise 3.3V |
| GND | GND |
| SDA | A4 |
| SCL | A5 |

Many OLED breakout boards accept 3.3–5 V power, but not all do. Check the module markings/specification before connecting VCC. The I2C address is commonly 0x3C; some modules use 0x3D.

## 4. Required Arduino Libraries
Install these libraries using Arduino IDE Library Manager:
1. **DHT sensor library** by Adafruit
2. **Adafruit Unified Sensor**
3. **Adafruit GFX Library**
4. **Adafruit SSD1306**

## 5. How It Works
1. The Nano initializes the DHT11 sensor and OLED display.
2. The DHT11 measures ambient temperature and relative humidity.
3. The Nano reads the sensor approximately every two seconds.
4. The OLED displays temperature in °C and humidity in %.
5. If a sensor reading fails, the display shows an error message.

## 6. Upload Instructions
1. Wire the DHT11 and OLED as described above.
2. Install all four required libraries.
3. Open `Temp_Monitor_System.ino` in Arduino IDE.
4. Select **Tools → Board → Arduino Nano**.
5. Select the correct processor option for your Nano (commonly ATmega328P; older clones may require ATmega328P (Old Bootloader)).
6. Select the correct port and upload the sketch.

## 7. Troubleshooting
- **OLED blank:** Check power, common GND, SDA=A4, SCL=A5, and the I2C address (0x3C or 0x3D).
- **DHT error:** Check VCC, GND, DATA on D2, and the sensor pinout. Add a 4.7 kΩ–10 kΩ pull-up from DATA to VCC for a bare sensor if needed.
- **Unstable readings:** Keep the sensor away from heat sources and allow it time to stabilize.
- **Library errors:** Confirm all four libraries are installed.

## 8. Notes and Limitations
The DHT11 is a basic sensor with limited accuracy and a relatively slow update rate. The sketch waits two seconds between readings. Use a regulated supply and verify the OLED module's permitted voltage before powering it.

## 9. Source Code
The Arduino sketch is provided as `Temp_Monitor_System.ino`.
