# PROJECT DOCUMENTATION
# Flood Detection System

**Project ID:** ATL-009

**Category:** Smart Home and Automation

## 1. Introduction

Flooding and rising water levels can cause damage to homes, buildings, agricultural areas, and infrastructure. Monitoring water levels and providing early warnings can help people become aware of potentially dangerous conditions.

The Flood Detection System is an Arduino-based educational prototype that monitors water levels using an analog water-level sensor. It uses four LEDs to indicate different water-level stages and a buzzer to provide an audible warning when the sensor reading reaches the programmed peak-level threshold.

## 2. Problem Statement

Rising water levels may become dangerous when they are not monitored. A simple electronic system that detects changes in water level and provides warnings can help demonstrate the importance of early flood detection.

This project provides a basic solution using an Arduino UNO, a water-level sensor, LEDs, and a buzzer.

## 3. Aim

To design and develop an Arduino-based flood detection system that monitors water levels and provides visual and audio alerts at different water-level stages.

## 4. Objectives

- Detect water levels using an analog sensor.
- Read sensor values through Arduino UNO.
- Divide the readings into four water-level stages.
- Indicate water levels using four LEDs.
- Activate a buzzer when the peak-level threshold is reached.
- Display water-level readings through the Serial Monitor.

## 5. Components Required

1. Arduino UNO – 1
2. Analog Water-Level Sensor – 1
3. Green LED – 1
4. Yellow LED – 1
5. Blue LED – 1
6. Red LED – 1
7. 220Ω Resistors – 4
8. Buzzer – 1
9. Jumper Wires – As required
10. Breadboard – 1
11. USB Cable – 1

## 6. Block Diagram

**Water-Level Sensor → Arduino UNO → Water-Level Processing**

**Arduino UNO → Green LED + Yellow LED + Blue LED + Red LED + Buzzer**

The water-level sensor provides an analog signal to Arduino UNO. The Arduino processes the reading and activates the corresponding indicators according to the programmed thresholds.

## 7. Working Principle

The system works by measuring the analog output of a water-level sensor and comparing the reading with predefined threshold values.

### Step 1: Water-Level Sensing

The water-level sensor detects water and generates an analog output.

### Step 2: Analog Input

The sensor output is connected to analog pin A0 of Arduino UNO.

### Step 3: Reading the Sensor Value

Arduino reads the sensor value using:

`analogRead(WATER_SENSOR)`

On a standard Arduino UNO, the analog reading ranges from 0 to 1023.

### Step 4: Low Water Level

When the sensor reading is below 200:

- Green LED turns ON.
- Other LEDs remain OFF.
- Buzzer remains OFF.
- Serial Monitor displays "LOW WATER LEVEL".

### Step 5: Medium Water Level

When the sensor reading is 200 or above but below 400:

- Green LED turns ON.
- Yellow LED turns ON.
- Blue and red LEDs remain OFF.
- Buzzer remains OFF.
- Serial Monitor displays "MEDIUM WATER LEVEL".

### Step 6: High Water Level

When the sensor reading is 400 or above but below 650:

- Green LED turns ON.
- Yellow LED turns ON.
- Blue LED turns ON.
- Red LED remains OFF.
- Buzzer remains OFF.
- Serial Monitor displays "HIGH WATER LEVEL".

### Step 7: Peak Water Level

When the sensor reading is 650 or above:

- Green LED turns ON.
- Yellow LED turns ON.
- Blue LED turns ON.
- Red LED turns ON.
- Buzzer turns ON.
- Serial Monitor displays a peak-water-level warning.

## 8. Circuit Connections

### Water-Level Sensor

| Sensor Pin | Arduino UNO |
|---|---|
| VCC | 5V, if supported by the module |
| GND | GND |
| Analog Output (AO) | A0 |

### LED Connections

| LED | Arduino UNO Pin |
|---|---|
| Green LED Anode (+) | D3 through 220Ω resistor |
| Yellow LED Anode (+) | D4 through 220Ω resistor |
| Blue LED Anode (+) | D5 through 220Ω resistor |
| Red LED Anode (+) | D6 through 220Ω resistor |
| All LED Cathodes (-) | GND |

### Buzzer Connection

| Buzzer Pin | Arduino UNO |
|---|---|
| Positive (+) | D7 |
| Negative (-) | GND |

Use a suitable transistor driver if the buzzer requires more current than an Arduino output pin can safely provide.

## 9. Arduino Source Code

The following program is based on the supplied project code.

```cpp
#define WATER_SENSOR A0

#define GREEN_LED 3
#define YELLOW_LED 4
#define BLUE_LED 5
#define RED_LED 6
#define BUZZER 7

int waterValue = 0;

void setup() {
  Serial.begin(9600);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(BLUE_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  Serial.println("WATER LEVEL SENSOR TEST");
}

void loop() {

  waterValue = analogRead(WATER_SENSOR);

  Serial.print("Water Level Sensor Value: ");
  Serial.println(waterValue);

  // Turn everything OFF first
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(BLUE_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);

  if (waterValue < 200) {

    // LOW WATER
    digitalWrite(GREEN_LED, HIGH);
    Serial.println("LOW WATER LEVEL");

  }

  else if (waterValue < 400) {

    // MEDIUM WATER
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(YELLOW_LED, HIGH);
    Serial.println("MEDIUM WATER LEVEL");

  }

  else if (waterValue < 650) {

    // HIGH WATER
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(YELLOW_LED, HIGH);
    digitalWrite(BLUE_LED, HIGH);
    Serial.println("HIGH WATER LEVEL");

  }

  else {

    // PEAK WATER LEVEL
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(YELLOW_LED, HIGH);
    digitalWrite(BLUE_LED, HIGH);
    digitalWrite(RED_LED, HIGH);

    digitalWrite(BUZZER, HIGH);

    Serial.println("WARNING! PEAK WATER LEVEL!");
    Serial.println("BUZZER ACTIVATED");

  }

  delay(500);
}
```

## 10. Program Explanation

| Code | Purpose |
|---|---|
| `#define WATER_SENSOR A0` | Defines analog pin A0 for the water sensor |
| `#define GREEN_LED 3` | Assigns D3 to the green LED |
| `#define YELLOW_LED 4` | Assigns D4 to the yellow LED |
| `#define BLUE_LED 5` | Assigns D5 to the blue LED |
| `#define RED_LED 6` | Assigns D6 to the red LED |
| `#define BUZZER 7` | Assigns D7 to the buzzer |
| `analogRead(WATER_SENSOR)` | Reads the analog sensor value |
| `waterValue < 200` | Checks for low water level |
| `waterValue < 400` | Checks for medium water level after the first condition fails |
| `waterValue < 650` | Checks for high water level after the earlier conditions fail |
| `else` | Detects readings of 650 or above |
| `delay(500)` | Adds a 500-millisecond delay between readings |

## 11. Water-Level Threshold Table

| Sensor Reading | Water-Level Stage | Green | Yellow | Blue | Red | Buzzer |
|---|---|---|---|---|---|---|
| 0–199 | Low | ON | OFF | OFF | OFF | OFF |
| 200–399 | Medium | ON | ON | OFF | OFF | OFF |
| 400–649 | High | ON | ON | ON | OFF | OFF |
| 650–1023 | Peak | ON | ON | ON | ON | ON |

These ranges reflect the exact conditions in the supplied program.

## 12. Expected Output

The Serial Monitor displays:

- Water Level Sensor Value
- LOW WATER LEVEL
- MEDIUM WATER LEVEL
- HIGH WATER LEVEL
- WARNING! PEAK WATER LEVEL!
- BUZZER ACTIVATED

The messages depend on the current sensor reading.

## 13. Applications

- Flood detection demonstrations
- Water-level monitoring
- Basement water warning prototypes
- Water tank monitoring
- Environmental monitoring projects
- School and college STEM exhibitions

## 14. Advantages

- Simple and affordable design.
- Four-stage water-level indication.
- Visual warning through LEDs.
- Audible warning at peak level.
- Continuous sensor monitoring.
- Easy to modify and expand.

## 15. Limitations

- The sensor monitors water only at its installed location.
- Sensor readings can vary with water conditions and sensor quality.
- The threshold values require calibration.
- The basic prototype does not provide remote alerts.
- The system does not automatically control water flow.
- It is an educational prototype, not a certified flood-warning device.

## 16. Safety Precautions

- Keep the Arduino UNO and breadboard away from water.
- Expose only the sensing section of the sensor to water.
- Check the sensor's operating voltage before connecting it.
- Use a separate 220Ω resistor for each LED.
- Use a transistor driver if the buzzer current exceeds the safe output-pin capability.
- Disconnect power before changing circuit connections.

## 17. Future Improvements

- Add an OLED display to show the current sensor reading.
- Add GSM or Wi-Fi communication for remote alerts.
- Add a mobile application for monitoring.
- Add multiple water-level sensors.
- Add a relay-controlled pump or valve.
- Record water-level readings with date and time.
- Add a rechargeable backup power supply.

## 18. Conclusion

The Flood Detection System demonstrates how an Arduino UNO and analog water-level sensor can be used to monitor rising water levels and generate visual and audio warnings.

The four LEDs provide different levels of indication, while the buzzer alerts users when the sensor reading reaches the peak threshold.

The project provides practical learning in analog sensor interfacing, conditional programming, digital output control, and basic flood-monitoring technology.