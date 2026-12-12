/*
  Arduino UNO Step Counter
  Sensor: MPU6050 (I2C)
  Display: 16x2 I2C LCD

  Wiring:
    MPU6050: VCC->5V* GND->GND SDA->A4 SCL->A5
    LCD:     VCC->5V  GND->GND SDA->A4 SCL->A5
  *Use 5V only with a breakout board designed for 5V input.
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define MPU6050_ADDR 0x68
#define LCD_ADDRESS  0x27   // Common alternatives: 0x3F
#define LCD_COLUMNS  16
#define LCD_ROWS     2

LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLUMNS, LCD_ROWS);

const float STEP_THRESHOLD_G = 0.18f;          // Tune for sensor placement
const unsigned long STEP_COOLDOWN_MS = 280;    // Reject duplicate peaks
const unsigned long LCD_UPDATE_MS = 250;

long stepCount = 0;
float baselineG = 1.0f;
bool armedForStep = true;
unsigned long lastStepTime = 0;
unsigned long lastLcdUpdate = 0;

void writeMPURegister(byte reg, byte value) {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission();
}

bool readAcceleration(float &ax, float &ay, float &az) {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x3B); // ACCEL_XOUT_H
  if (Wire.endTransmission(false) != 0) return false;

  if (Wire.requestFrom(MPU6050_ADDR, (byte)6, (byte)true) != 6) return false;

  int16_t rawX = (Wire.read() << 8) | Wire.read();
  int16_t rawY = (Wire.read() << 8) | Wire.read();
  int16_t rawZ = (Wire.read() << 8) | Wire.read();

  // MPU6050 sensitivity at ±2 g: 16384 LSB/g
  ax = rawX / 16384.0f;
  ay = rawY / 16384.0f;
  az = rawZ / 16384.0f;
  return true;
}

void showDisplay(const char *status) {
  lcd.setCursor(0, 0);
  lcd.print("Steps: ");
  lcd.print(stepCount);
  lcd.print("       "); // clear leftover digits

  lcd.setCursor(0, 1);
  lcd.print(status);
  lcd.print("             ");
}

void setup() {
  Wire.begin();
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Step Counter");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");

  // Wake MPU6050 from sleep and select ±2 g accelerometer range.
  writeMPURegister(0x6B, 0x00); // PWR_MGMT_1
  delay(100);
  writeMPURegister(0x1C, 0x00); // ACCEL_CONFIG: ±2 g
  delay(100);

  float ax, ay, az;
  // Initial baseline estimate while sensor is still.
  for (int i = 0; i < 40; i++) {
    if (readAcceleration(ax, ay, az)) {
      float magnitude = sqrt(ax * ax + ay * ay + az * az);
      baselineG = 0.9f * baselineG + 0.1f * magnitude;
    }
    delay(20);
  }

  lcd.clear();
  showDisplay("Ready to walk");
}

void loop() {
  float ax, ay, az;

  if (!readAcceleration(ax, ay, az)) {
    showDisplay("MPU6050 error");
    delay(200);
    return;
  }

  float magnitudeG = sqrt(ax * ax + ay * ay + az * az);

  // Low-pass baseline tracks gravity and slow orientation changes.
  float motionG = magnitudeG - baselineG;
  baselineG = 0.995f * baselineG + 0.005f * magnitudeG;

  unsigned long now = millis();

  if (motionG > STEP_THRESHOLD_G && armedForStep &&
      (now - lastStepTime >= STEP_COOLDOWN_MS)) {
    stepCount++;
    lastStepTime = now;
    armedForStep = false;
    Serial.print("Steps: ");
    Serial.println(stepCount);
  }

  // Re-arm after the signal falls below a lower threshold (hysteresis).
  if (motionG < STEP_THRESHOLD_G * 0.35f) {
    armedForStep = true;
  }

  if (now - lastLcdUpdate >= LCD_UPDATE_MS) {
    showDisplay((now - lastStepTime < 1500 && stepCount > 0)
                ? "Walking..." : "Ready to walk");
    lastLcdUpdate = now;
  }

  delay(10);
}
