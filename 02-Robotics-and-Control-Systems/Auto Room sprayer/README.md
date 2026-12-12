# Automatic Room Freshener (Arduino UNO + PIR + SG90)

## 1. Project overview
This project uses a PIR motion sensor to detect a person entering or moving within a room. An Arduino UNO then moves an SG90 servo motor to press the actuator of a compatible aerosol air-freshener can briefly. A cooldown period prevents repeated spraying while motion continues.

## 2. Components
- Arduino UNO
- PIR motion sensor (HC-SR501 or equivalent)
- SG90 micro servo
- Compatible, unmodified aerosol air-freshener can and a stable mechanical holder
- Jumper wires
- Regulated 5 V supply for the servo (recommended)
- USB cable / suitable Arduino supply

## 3. Wiring

| Component | Pin | Arduino / Supply |
|---|---|---|
| PIR sensor | VCC | 5V |
| PIR sensor | GND | GND |
| PIR sensor | OUT | D2 |
| SG90 servo | Signal (orange/yellow) | D9 |
| SG90 servo | VCC (red) | External regulated 5 V recommended |
| SG90 servo | GND (brown/black) | Supply GND and Arduino GND |

**Important:** Connect the external servo supply ground to Arduino GND. Do not power a servo from the UNO 5V pin if it causes resets or unstable operation. The servo's power supply must be suitable for its stall current.

## 4. Mechanical setup
Secure the servo and can so the servo horn gently presses the can's normal spray actuator. Keep the can upright and use a holder that prevents tipping. Adjust the servo's rest and press angles in the sketch to match your bracket. Test the servo motion without the can first.

## 5. Arduino IDE setup
1. Connect the Arduino UNO to your computer.
2. Open `Automatic_Room_Freshener.ino`.
3. Select **Arduino UNO** under Tools → Board and the correct port.
4. The sketch uses the built-in `Servo` library; no additional library installation is normally needed.
5. Upload the sketch and test with the aerosol can removed before fitting the can.

## 6. Working principle
1. The PIR sensor outputs HIGH when it detects motion.
2. The UNO checks that the cooldown interval has elapsed.
3. The servo moves from its rest angle to its press angle, holds briefly, then returns.
4. The system waits for the cooldown interval before allowing another spray.

## 7. Tuning
- `REST_ANGLE`: servo's non-press position.
- `PRESS_ANGLE`: position that depresses the actuator. Adjust in small increments.
- `SPRAY_HOLD_MS`: how long the servo holds the actuator.
- `COOLDOWN_MS`: minimum time between sprays.
- `PIR_WARMUP_MS`: startup settling time for the PIR sensor.

Start with the aerosol can removed. Confirm that the horn moves freely and cannot jam or continuously press the actuator.

## 8. Safety
- Use only a commercially manufactured, unmodified aerosol can with its original actuator.
- Never puncture, heat, dismantle, refill, or otherwise modify a pressurized can.
- Follow the can label: keep away from flames, sparks, heat, and ignition sources.
- Use in a ventilated area and avoid spraying toward people, pets, food, electronics, or hot surfaces.
- Keep the mechanism stable and prevent accidental or continuous actuation.
- This is a prototype; supervise operation and follow the aerosol manufacturer's instructions.

## 9. Limitations
PIR sensors detect changes in infrared energy and may not detect a stationary person. Room temperature, sensor placement, pets, and airflow can affect triggering. The project is a demonstration and should not replace a commercially certified dispenser.
