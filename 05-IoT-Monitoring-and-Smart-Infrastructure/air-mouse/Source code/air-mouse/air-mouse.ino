
#include <Wire.h>
#include <BleMouse.h>
#include <math.h>

// =====================================
// DON'T CHANGE BLUETOOTH DEVICE NAME
// =====================================
BleMouse bleMouse("Air Mouse", "Er. Tahir", 100);

// MPU6050
#define MPU_ADDR_1 0x68
#define MPU_ADDR_2 0x69

#define LEFT_BUTTON  32
#define RIGHT_BUTTON 33

#define RAD_TO_DEG 57.2957795

// =====================================
// MOUSE SETTINGS
// =====================================
float SENSITIVITY = 2.2;
float DEAD_ZONE = 0.02;

float MOUSE_X_SIGN = 1.0;
float MOUSE_Y_SIGN = -1.0;

const float GYRO_SCALE = 131.0;
const float FILTER_ALPHA = 0.98;

// =====================================
// MPU VARIABLES
// =====================================
uint8_t mpuAddress = MPU_ADDR_1;

float gyroXOffset = 0;
float gyroYOffset = 0;
float gyroZOffset = 0;

float rollAngle = 0;
float pitchAngle = 0;

float previousRoll = 0;
float previousPitch = 0;

float mouseXAccumulator = 0;
float mouseYAccumulator = 0;

unsigned long previousMicros = 0;

// =====================================
// BUTTON VARIABLES
// =====================================
struct Button {
  byte pin;
  byte mouseCode;
  bool stableState;
  bool lastReading;
  unsigned long lastChange;
};

Button leftButton = {
  LEFT_BUTTON, MOUSE_LEFT, HIGH, HIGH, 0
};

Button rightButton = {
  RIGHT_BUTTON, MOUSE_RIGHT, HIGH, HIGH, 0
};

// =====================================
// MPU REGISTER FUNCTIONS
// =====================================
bool writeRegister(byte reg, byte value) {

  Wire.beginTransmission(mpuAddress);
  Wire.write(reg);
  Wire.write(value);

  return Wire.endTransmission() == 0;
}

bool readMotion(
  int16_t &ax, int16_t &ay, int16_t &az,
  int16_t &gx, int16_t &gy, int16_t &gz
) {

  Wire.beginTransmission(mpuAddress);
  Wire.write(0x3B);

  if (Wire.endTransmission(false) != 0)
    return false;

  Wire.requestFrom(mpuAddress, (uint8_t)14);

  if (Wire.available() < 14)
    return false;

  ax = (Wire.read() << 8) | Wire.read();
  ay = (Wire.read() << 8) | Wire.read();
  az = (Wire.read() << 8) | Wire.read();

  Wire.read();
  Wire.read(); // Temperature

  gx = (Wire.read() << 8) | Wire.read();
  gy = (Wire.read() << 8) | Wire.read();
  gz = (Wire.read() << 8) | Wire.read();

  return true;
}

// =====================================
// FIND MPU6050
// =====================================
bool findMPU() {

  byte addresses[] = {MPU_ADDR_1, MPU_ADDR_2};

  for (byte i = 0; i < 2; i++) {

    Wire.beginTransmission(addresses[i]);

    if (Wire.endTransmission() == 0) {

      mpuAddress = addresses[i];

      Serial.print("MPU found at: 0x");
      Serial.println(mpuAddress, HEX);

      return true;
    }
  }

  return false;
}

// =====================================
// CALIBRATION
// Keep sensor stationary!
// =====================================
void calibrateMPU() {

  Serial.println("Calibrating MPU6050...");
  Serial.println("Keep ESP32 and sensor stationary.");

  long gxSum = 0;
  long gySum = 0;
  long gzSum = 0;

  int16_t ax, ay, az, gx, gy, gz;

  int samples = 500;
  int successfulSamples = 0;

  for (int i = 0; i < samples; i++) {

    if (readMotion(ax, ay, az, gx, gy, gz)) {

      gxSum += gx;
      gySum += gy;
      gzSum += gz;

      successfulSamples++;
    }

    delay(3);
  }

  if (successfulSamples > 0) {

    gyroXOffset = (float)gxSum / successfulSamples;
    gyroYOffset = (float)gySum / successfulSamples;
    gyroZOffset = (float)gzSum / successfulSamples;
  }

  Serial.println("Calibration complete!");
}

// =====================================
// INITIALIZE MPU
// =====================================
bool initializeMPU() {

  if (!findMPU())
    return false;

  writeRegister(0x6B, 0x00); // Wake up
  delay(100);

  writeRegister(0x1A, 0x03); // Digital low pass filter
  writeRegister(0x19, 0x04); // Sample rate divider
  writeRegister(0x1B, 0x00); // Gyro +/- 250 degrees/sec
  writeRegister(0x1C, 0x00); // Accelerometer +/- 2g

  calibrateMPU();

  int16_t ax, ay, az, gx, gy, gz;

  if (!readMotion(ax, ay, az, gx, gy, gz))
    return false;

  rollAngle = atan2((float)ay, (float)az) * RAD_TO_DEG;

  pitchAngle = atan2(
    -(float)ax,
    sqrt((float)ay * ay + (float)az * az)
  ) * RAD_TO_DEG;

  previousRoll = rollAngle;
  previousPitch = pitchAngle;

  return true;
}

// =====================================
// BUTTON CONTROL WITH DEBOUNCING
// =====================================
void updateButton(Button &button) {

  bool reading = digitalRead(button.pin);

  if (reading != button.lastReading) {
    button.lastChange = millis();
    button.lastReading = reading;
  }

  if (millis() - button.lastChange >= 25) {

    if (reading != button.stableState) {

      button.stableState = reading;

      if (reading == LOW) {

        bleMouse.press(button.mouseCode);

        Serial.println(
          button.mouseCode == MOUSE_LEFT
          ? "LEFT CLICK"
          : "RIGHT CLICK"
        );

      } else {

        bleMouse.release(button.mouseCode);
      }
    }
  }
}

// =====================================
// AIR MOUSE MOVEMENT
// =====================================
void updateMouse() {

  int16_t ax, ay, az, gx, gy, gz;

  if (!readMotion(ax, ay, az, gx, gy, gz))
    return;

  unsigned long currentMicros = micros();

  float dt = (currentMicros - previousMicros) / 1000000.0;

  previousMicros = currentMicros;

  if (dt <= 0 || dt > 0.05)
    return;

  // Accelerometer angles
  float accelRoll =
    atan2((float)ay, (float)az) * RAD_TO_DEG;

  float accelPitch =
    atan2(
      -(float)ax,
      sqrt((float)ay * ay + (float)az * az)
    ) * RAD_TO_DEG;

  // Gyroscope angular velocity
  float gyroX =
    (gx - gyroXOffset) / GYRO_SCALE;

  float gyroY =
    (gy - gyroYOffset) / GYRO_SCALE;

  // Complementary filter
  rollAngle =
    FILTER_ALPHA * (rollAngle + gyroX * dt)
    + (1.0 - FILTER_ALPHA) * accelRoll;

  pitchAngle =
    FILTER_ALPHA * (pitchAngle + gyroY * dt)
    + (1.0 - FILTER_ALPHA) * accelPitch;

  // Calculate angle changes
  float deltaRoll = rollAngle - previousRoll;
  float deltaPitch = pitchAngle - previousPitch;

  previousRoll = rollAngle;
  previousPitch = pitchAngle;

  // Apply dead zone
  if (fabs(deltaRoll) < DEAD_ZONE)
    deltaRoll = 0;

  if (fabs(deltaPitch) < DEAD_ZONE)
    deltaPitch = 0;

  // Convert movement to mouse pixels
  mouseXAccumulator +=
    deltaRoll * SENSITIVITY * MOUSE_X_SIGN;

  mouseYAccumulator +=
    deltaPitch * SENSITIVITY * MOUSE_Y_SIGN;

  int moveX = (int)mouseXAccumulator;
  int moveY = (int)mouseYAccumulator;

  mouseXAccumulator -= moveX;
  mouseYAccumulator -= moveY;

  moveX = constrain(moveX, -127, 127);
  moveY = constrain(moveY, -127, 127);

  if (moveX != 0 || moveY != 0) {

    bleMouse.move(moveX, moveY);
  }
}

// =====================================
// SETUP
// =====================================
void setup() {

  Serial.begin(115200);

  pinMode(LEFT_BUTTON, INPUT_PULLUP);
  pinMode(RIGHT_BUTTON, INPUT_PULLUP);

  Wire.begin(21, 22);
  Wire.setClock(100000);

  delay(500);

  Serial.println();
  Serial.println("==========================");
  Serial.println("ESP32 AIR MOUSE");
  Serial.println("==========================");

  if (!initializeMPU()) {

    Serial.println("ERROR: MPU6050 NOT FOUND!");

    while (true) {
      delay(1000);
    }
  }

  Serial.println("MPU6050 READY");

  // Start Bluetooth HID mouse
  bleMouse.begin();

  Serial.println("Bluetooth initialization started.");
  Serial.println("Bluetooth name: Air Mouse");
}

// =====================================
// MAIN LOOP
// =====================================
void loop() {

  if (bleMouse.isConnected()) {

    updateMouse();

    updateButton(leftButton);
    updateButton(rightButton);

  }

  delay(10);
}
