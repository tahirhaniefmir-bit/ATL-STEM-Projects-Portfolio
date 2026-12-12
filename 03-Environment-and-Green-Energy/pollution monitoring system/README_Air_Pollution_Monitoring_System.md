# Air Pollution Monitoring System Using Arduino, MQ-135 and Dust Sensor

## 1. Project Overview

This project is a simple air-pollution monitoring system built using an Arduino, an MQ-135 gas sensor, a dust sensor, and a 16×2 I2C LCD. The Arduino reads analog values from both sensors, displays the readings on the LCD, and sends them to the Serial Monitor.

An LED acts as a pollution-level indicator. It turns ON if either sensor reading rises above its configured threshold. Otherwise, the LED remains OFF.

> **Important:** The displayed values are raw analog readings (typically 0–1023 on an Arduino Uno), not calibrated gas concentrations or particulate-matter measurements. The thresholds in the sketch are starting values and must be adjusted through testing and calibration.

## 2. Objectives

- Monitor changes in air quality using an MQ-135 sensor.
- Read an analog output from a dust sensor.
- Display both sensor readings on a 16×2 I2C LCD.
- Send sensor readings to the Arduino Serial Monitor.
- Turn on an LED when either reading exceeds its threshold.
- Demonstrate basic sensor interfacing and embedded-system programming.

## 3. Components Required

| No. | Component | Quantity | Purpose |
|---:|---|---:|---|
| 1 | Arduino Uno or compatible board | 1 | Reads sensors and controls the display and LED |
| 2 | MQ-135 air-quality / gas sensor module | 1 | Detects changes in certain gases and air quality |
| 3 | Analog-output dust sensor module | 1 | Provides a signal related to airborne dust |
| 4 | 16×2 LCD with I2C backpack | 1 | Displays sensor readings |
| 5 | LED | 1 | Visual pollution-threshold indicator |
| 6 | Current-limiting resistor for LED (e.g. 220–330 Ω) | 1 | Limits LED current |
| 7 | Breadboard | 1 | Circuit prototyping |
| 8 | Jumper wires | As required | Electrical connections |
| 9 | USB cable | 1 | Programming and USB power |
| 10 | Suitable regulated power supply | 1, if required | Powers the system and sensors |

**Dust sensor note:** The code only reads an analog signal on A1. Select a dust-sensor module that provides a compatible analog output. Different dust sensors have different power, signal-conditioning, and sampling requirements. For example, some optical dust sensors require timed LED control and a load resistor; this sketch does not implement those sensor-specific procedures.

## 4. Pin Connections

The following table describes the connections assumed by the supplied sketch.

### 4.1 MQ-135 Sensor

| MQ-135 module pin | Arduino Uno |
|---|---|
| AO | A0 |
| VCC | Module-rated supply (check the module) |
| GND | GND |

The sketch reads the sensor's analog output using `analogRead(A0)`. If the module has a digital output pin, it is not used by this program.

### 4.2 Dust Sensor

| Dust sensor signal | Arduino Uno |
|---|---|
| Analog output | A1 |
| VCC | As specified by the sensor |
| GND | GND |

Follow the datasheet for the selected dust sensor. Do not assume its supply voltage or output voltage is compatible with the Arduino without checking.

### 4.3 I2C LCD (16×2)

| LCD I2C pin | Arduino Uno |
|---|---|
| SDA | A4 |
| SCL | A5 |
| VCC | Supply specified for the LCD backpack |
| GND | GND |

The sketch uses I2C address `0x27`. Some LCD backpacks use a different address, such as `0x3F`; change the address in the code if required.

### 4.4 LED Indicator

| LED connection | Arduino Uno |
|---|---|
| LED anode (+), through a 220–330 Ω resistor | D8 |
| LED cathode (−) | GND |

Use a current-limiting resistor in series with the LED.

## 5. Working Principle

1. The MQ-135 sensor produces an analog output related to the gases and air-quality conditions it detects.
2. The dust sensor provides an analog signal related to airborne particles, according to the sensor's design.
3. The Arduino reads the MQ-135 output from A0 and the dust-sensor output from A1.
4. The readings are printed to the Serial Monitor at 9600 baud.
5. The LCD displays the MQ-135 and dust readings.
6. The Arduino compares both readings with their configured thresholds.
7. If the MQ-135 reading is greater than 400 **or** the dust reading is greater than 300, the LED turns ON. Otherwise, it turns OFF.
8. The loop repeats approximately once per second.

## 6. Threshold Settings

The supplied program defines these initial thresholds:

| Sensor | Arduino input | Initial threshold |
|---|---|---:|
| MQ-135 | A0 | 400 |
| Dust sensor | A1 | 300 |

The condition in the sketch is:

```cpp
if (mqValue > MQ_THRESHOLD || dustValue > DUST_THRESHOLD) {
    digitalWrite(LED_PIN, HIGH);
} else {
    digitalWrite(LED_PIN, LOW);
}
```

The `||` operator means **OR**: the LED turns ON if either sensor reading exceeds its threshold.

These values are raw ADC thresholds, not universal pollution limits. Determine suitable thresholds by collecting readings in the intended environment and calibrating the sensors. Sensor readings can vary with supply voltage, warm-up time, temperature, humidity, sensor age, and module design.

## 7. Software Requirements

- Arduino IDE
- Arduino Uno board support
- `Wire` library (normally included with the Arduino AVR board package)
- `LiquidCrystal_I2C` library compatible with the installed LCD backpack
- USB cable for uploading the sketch

## 8. Program Setup

1. Install the Arduino IDE.
2. Install or select the appropriate Arduino board package.
3. Install a compatible `LiquidCrystal_I2C` library if it is not already available.
4. Connect the LCD, MQ-135 sensor, dust sensor, and LED as described above.
5. Connect the Arduino to the computer using USB.
6. Open the supplied sketch in the Arduino IDE.
7. Select the correct board and serial port.
8. Upload the program.
9. Open the Serial Monitor and select **9600 baud**.
10. Check the LCD and Serial Monitor for sensor readings.

## 9. LCD and Serial Monitor Output

The LCD displays the two raw readings in this format:

```text
MQ:  <reading>
Dust:<reading>
```

The Serial Monitor prints a line similar to:

```text
MQ135 = 420   Dust = 315
```

The actual values depend on the sensors and surrounding air conditions.

## 10. Applications

- Educational air-quality monitoring demonstrations
- Indoor environmental monitoring prototypes
- Basic pollution-alert projects
- Sensor-interfacing experiments
- Demonstrations of analog input and I2C LCD communication

This prototype should not be used as a certified air-quality instrument or as a substitute for a calibrated safety monitor.

## 11. Advantages

- Simple Arduino-based design
- Displays two sensor readings together
- Serial output helps with testing and calibration
- LED gives a quick visual indication
- Uses commonly available development components

## 12. Limitations

- The sketch displays raw analog values, not calibrated ppm or PM2.5/PM10 concentrations.
- The MQ-135 requires appropriate warm-up and calibration; it is not a selective, precision instrument for identifying a single gas.
- The dust-sensor model is not specified, so its measurement method and calibration cannot be confirmed.
- A generic `analogRead()` may not be sufficient for dust sensors that require timed sampling or LED control.
- The LED provides only a threshold alert and does not identify which sensor triggered it.
- Readings can be affected by temperature, humidity, supply voltage, and sensor ageing.

## 13. Future Improvements

- Identify the exact dust-sensor model and implement its recommended sampling sequence.
- Calibrate the MQ-135 and dust sensor using appropriate reference methods.
- Convert sensor readings to meaningful engineering units only when supported by sensor calibration.
- Add a buzzer for an audible alert.
- Add data logging to an SD card or computer.
- Add wireless monitoring using Bluetooth or Wi-Fi.
- Display a clear status such as `NORMAL` or `ALERT` on the LCD.
- Add averaging or filtering to reduce fluctuations.

## 14. Safety and Build Notes

- Check the voltage requirements of each sensor module and the LCD backpack before connecting power.
- Do not exceed the Arduino input-voltage range on A0 or A1.
- Use a series resistor with the LED.
- Allow the MQ-135 sensor to warm up according to its datasheet before relying on readings.
- Keep wiring secure and avoid short circuits.
- Do not use this uncalibrated prototype for life-safety decisions or to certify that an environment is safe.

## 15. Conclusion

The Air Pollution Monitoring System demonstrates how an Arduino can read analog signals from an MQ-135 sensor and a dust sensor, display the readings on a 16×2 I2C LCD, and provide an LED alert when either reading exceeds a selected threshold.

The project is suitable as an educational prototype for learning sensor interfacing, analog input, I2C display communication, and threshold-based control. For dependable air-quality measurements, the exact sensors must be identified and calibrated, and their recommended operating procedures must be followed.

## 16. License

Add your preferred open-source license before publishing or distributing this project.
