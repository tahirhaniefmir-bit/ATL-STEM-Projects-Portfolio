# PROJECT DOCUMENTATION
# Water Leakage Detection System

**Project ID:** ATL-007

**Category:** Smart Home and Automation

## 1. Introduction

Water leakage can cause damage to buildings, furniture, electrical equipment, and other household materials. Early detection can help reduce water wastage and prevent damage.

The Water Leakage Detection System is an Arduino-based project that detects the presence of water using an analog water sensor. When water is detected above a programmed threshold, the system activates a red LED and buzzer to alert the user.

## 2. Problem Statement

Water leakage in homes, laboratories, and other buildings may go unnoticed until significant damage occurs.

This project provides a simple electronic solution that detects the presence of water and alerts the user through visual and audio indications.

## 3. Aim

To design and develop an Arduino-based water leakage detection system using a water sensor, red LED, and buzzer.

## 4. Objectives

- Detect water using an analog water sensor.
- Read and monitor sensor values through Arduino UNO.
- Compare sensor readings with a predefined threshold.
- Activate an LED and buzzer when water is detected.
- Display sensor readings through the Serial Monitor.
- Understand the working of an automatic alert system.

## 5. Components Required

1. Arduino UNO
2. Water Sensor
3. Red LED
4. 220Ω Resistor
5. Buzzer
6. Jumper Wires
7. USB Cable or suitable power supply
8. Breadboard, if required

## 6. Block Diagram

**Water Sensor → Arduino UNO → Decision Based on Threshold → Red LED + Buzzer**

The water sensor provides an analog signal to Arduino UNO. The Arduino processes the signal and controls the LED and buzzer according to the programmed threshold.

## 7. Working Principle

The system works on the principle of water detection using an electronic sensing element.

### Step 1: Sensor Monitoring

The water sensor continuously monitors the presence of water.

### Step 2: Analog Signal

The sensor provides an analog output connected to Arduino analog pin A1.

### Step 3: Reading the Sensor Value

Arduino reads the sensor output using the `analogRead()` function.

The analog reading on a standard Arduino UNO ranges from 0 to 1023.

### Step 4: Threshold Comparison

The program compares the sensor value with a predefined threshold of 300.

### Step 5: Water Leakage Detected

If the sensor value is greater than 300:

- Red LED turns ON.
- Buzzer turns ON.
- Water detection is indicated.

### Step 6: No Water Detected

If the sensor value is 300 or below:

- Red LED turns OFF.
- Buzzer turns OFF.
- The system continues monitoring.

## 8. Circuit Connections

| Component | Arduino UNO Connection |
|---|---|
| Water Sensor VCC | 5V, if supported |
| Water Sensor GND | GND |
| Water Sensor Signal | A1 |
| Red LED Anode (+) | D2 through 220Ω resistor |
| Red LED Cathode (-) | GND |
| Buzzer Positive (+) | D3 |
| Buzzer Negative (-) | GND |

**Note:** The connection assumes a water sensor module with an analog output pin. Check the labels and voltage rating of your actual sensor.

## 9. Arduino Source Code

The following program continuously reads the water sensor and activates the LED and buzzer when the reading exceeds 300.

```cpp
#define WATER_SENSOR A1
#define RED_LED 2
#define BUZZER 3

int waterValue = 0;
int threshold = 300;

void setup() {
  Serial.begin(9600);

  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);
}

void loop() {

  waterValue = analogRead(WATER_SENSOR);

  Serial.print("Water Sensor Value: ");
  Serial.println(waterValue);

  if (waterValue > threshold) {

    // Water leakage detected
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER, HIGH);

  }
  else {

    // No water detected
    digitalWrite(RED_LED, LOW);
    digitalWrite(BUZZER, LOW);

  }

  delay(200);
}
```

## 10. Program Explanation

| Code | Purpose |
|---|---|
| `#define WATER_SENSOR A1` | Assigns analog pin A1 to the water sensor |
| `#define RED_LED 2` | Assigns digital pin D2 to the red LED |
| `#define BUZZER 3` | Assigns digital pin D3 to the buzzer |
| `analogRead(WATER_SENSOR)` | Reads the analog sensor value |
| `threshold = 300` | Sets the water detection threshold |
| `if (waterValue > threshold)` | Checks whether water is detected |
| `digitalWrite(RED_LED, HIGH)` | Turns ON the red LED |
| `digitalWrite(BUZZER, HIGH)` | Activates the buzzer |
| `delay(200)` | Adds a short delay between readings |

## 11. Expected Output

| Sensor Reading | Red LED | Buzzer | System Status |
|---|---|---|---|
| 0–300 | OFF | OFF | No water detected according to threshold |
| Above 300 | ON | ON | Water detected |

The actual sensor values depend on the sensor type, placement, and water conditions. The threshold of 300 is a starting value and should be calibrated using the actual sensor.

## 12. Applications

- Household water leakage detection
- Kitchen and bathroom monitoring
- Basement water detection
- Laboratory safety demonstrations
- Water overflow alert systems
- Smart home automation

## 13. Advantages

- Low-cost and simple design.
- Real-time water detection.
- Immediate audio and visual alert.
- Easy Arduino programming.
- Useful for educational demonstrations.

## 14. Limitations

- The system only detects water near the sensor.
- Sensor readings may vary depending on water conditions.
- The threshold may require calibration.
- The system does not automatically stop water flow.
- The basic version does not send remote notifications.

## 15. Safety Precautions

- Keep the Arduino UNO and breadboard away from water.
- Do not immerse the entire sensor module unless it is designed for immersion.
- Verify the sensor voltage before connecting it.
- Use a 220Ω resistor in series with the LED.
- Do not connect a high-current buzzer directly to the Arduino pin.
- Disconnect power before changing circuit connections.

## 16. Future Improvements

- Add an OLED display to show sensor readings.
- Add a relay to control a suitable water valve or pump.
- Send mobile notifications using Bluetooth or Wi-Fi.
- Install multiple sensors in different locations.
- Add a real-time clock for recording leakage events.
- Develop a smart home monitoring dashboard.

## 17. Conclusion

The Water Leakage Detection System successfully demonstrates the use of an Arduino UNO and water sensor to identify water presence and generate an alert.

Through this project, students learn analog sensor interfacing, threshold-based decision-making, digital output control, and basic automation.

The project can be further developed into a smart water monitoring system for homes and buildings.