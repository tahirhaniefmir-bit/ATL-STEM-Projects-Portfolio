#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// =================================================
// I2C LCD
// =================================================

LiquidCrystal_I2C lcd(0x27, 16, 2);


// =================================================
// COLOR SENSOR
// =================================================

#define P1 A0
#define P2 A1
#define P3 A2
#define P4 A3


// =================================================
// SERVO
// =================================================

#define SERVO_PIN 13

Servo scannerServo;


// =================================================
// MOTOR DRIVER
// =================================================

#define ENA 10
#define IN1 2
#define IN2 3

#define IN3 4
#define IN4 5
#define ENB 11


// =================================================
// ROBOT MOVEMENT
// =================================================

// Adjust this value so robot moves approximately 10 cm
#define MOVE_TIME_10CM 700

// Stop for 10 seconds
#define STOP_TIME 10000


// =================================================
// COLOR CALIBRATION
// YOUR READINGS
// =================================================

// RED
int redRef[4] = {
  48, 31, 43, 36
};

// GREEN
int greenRef[4] = {
  35, 29, 35, 29
};

// WHITE
int whiteRef[4] = {
  40, 36, 42, 37
};

// BLACK
int blackRef[4] = {
  61, 52, 62, 44
};


// =================================================
// COLOR THRESHOLD
// =================================================

#define COLOR_THRESHOLD 18


// =================================================
// SETUP
// =================================================

void setup() {

  Serial.begin(9600);

  // -----------------------------
  // Motor pins
  // -----------------------------

  pinMode(ENA, OUTPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(ENB, OUTPUT);


  // -----------------------------
  // Servo
  // -----------------------------

  scannerServo.attach(SERVO_PIN);

  scannerServo.write(0);


  // -----------------------------
  // Stop motors
  // -----------------------------

  stopRobot();


  // -----------------------------
  // LCD
  // -----------------------------

  lcd.init();
  lcd.backlight();

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("COLOR ROBOT");

  lcd.setCursor(0, 1);
  lcd.print("Starting...");

  delay(2000);


  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Ready!");

  delay(1000);


  Serial.println("================================");
  Serial.println("     COLOR SCANNING ROBOT");
  Serial.println("================================");
}


// =================================================
// READ COLOR SENSOR
// =================================================

void readSensor(int values[]) {

  values[0] = analogRead(P1);
  values[1] = analogRead(P2);
  values[2] = analogRead(P3);
  values[3] = analogRead(P4);
}


// =================================================
// CALCULATE DIFFERENCE
// =================================================

int calculateDifference(int readings[], int reference[]) {

  int total = 0;

  for (int i = 0; i < 4; i++) {

    int difference =
      readings[i] - reference[i];

    if (difference < 0) {
      difference = -difference;
    }

    total += difference;
  }

  return total;
}


// =================================================
// DETECT COLOR
// =================================================

String detectColor() {

  int readings[4];

  readSensor(readings);


  int redDifference =
    calculateDifference(readings, redRef);

  int greenDifference =
    calculateDifference(readings, greenRef);

  int whiteDifference =
    calculateDifference(readings, whiteRef);

  int blackDifference =
    calculateDifference(readings, blackRef);


  int minimumDifference = redDifference;

  String detectedColor = "RED";


  if (greenDifference < minimumDifference) {

    minimumDifference = greenDifference;

    detectedColor = "GREEN";
  }


  if (whiteDifference < minimumDifference) {

    minimumDifference = whiteDifference;

    detectedColor = "WHITE";
  }


  if (blackDifference < minimumDifference) {

    minimumDifference = blackDifference;

    detectedColor = "BLACK";
  }


  // Check if reading is close enough
  // to one of the calibrated colors

  if (minimumDifference > COLOR_THRESHOLD) {

    return "NONE";
  }


  return detectedColor;
}


// =================================================
// DISPLAY COLOR ON LCD
// =================================================

void showColorOnLCD(String color, int angle) {

  lcd.clear();

  lcd.setCursor(0, 0);

  lcd.print("COLOR: ");

  lcd.print(color);


  lcd.setCursor(0, 1);

  lcd.print("ANGLE: ");

  lcd.print(angle);

  lcd.print((char)223);

  Serial.println();
  Serial.println("==============================");

  Serial.print("COLOR FOUND: ");
  Serial.println(color);

  Serial.print("SERVO ANGLE: ");
  Serial.print(angle);
  Serial.println(" degrees");

  Serial.println("==============================");
}


// =================================================
// MOVE FORWARD
// =================================================

void moveForward() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);


  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);


  analogWrite(ENA, 180);
  analogWrite(ENB, 180);
}


// =================================================
// STOP ROBOT
// =================================================

void stopRobot() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);


  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);


  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}


// =================================================
// SERVO COLOR SCANNING
// =================================================

bool scanForColor() {

  Serial.println();
  Serial.println("Starting color scan...");
  Serial.println("Servo scanning 0 -> 180");


  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Scanning...");

  lcd.setCursor(0, 1);
  lcd.print("0 -> 180");


  // Start from 0 degrees

  scannerServo.write(0);

  delay(500);


  // Scan from 0 to 180

  for (int angle = 0; angle <= 180; angle++) {

    scannerServo.write(angle);

    // Give servo time to move

    delay(30);


    String color = detectColor();


    Serial.print("Angle: ");

    Serial.print(angle);

    Serial.print("  Color: ");

    Serial.println(color);


    // -----------------------------------------
    // COLOR FOUND
    // -----------------------------------------

    if (color != "NONE") {

      // Stop servo at detected angle

      scannerServo.write(angle);

      delay(300);


      // Show result on LCD

      showColorOnLCD(color, angle);


      // Keep servo at this position
      // for 5 seconds

      delay(5000);


      return true;
    }
  }


  // -----------------------------------------
  // NO COLOR FOUND
  // -----------------------------------------

  Serial.println("No recognized color found.");


  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("No Color");

  lcd.setCursor(0, 1);
  lcd.print("Found");


  scannerServo.write(90);

  delay(2000);


  return false;
}


// =================================================
// MAIN LOOP
// =================================================

void loop() {

  // =================================================
  // STEP 1: MOVE APPROXIMATELY 10 CM
  // =================================================

  Serial.println();
  Serial.println("Moving approximately 10 cm...");


  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Moving...");

  lcd.setCursor(0, 1);
  lcd.print("Next: 10 cm");


  moveForward();

  delay(MOVE_TIME_10CM);


  // =================================================
  // STEP 2: STOP
  // =================================================

  stopRobot();


  Serial.println("Robot stopped.");


  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("ROBOT STOPPED");

  lcd.setCursor(0, 1);
  lcd.print("Wait 10 seconds");


  // =================================================
  // STEP 3: WAIT 10 SECONDS
  // =================================================

  delay(STOP_TIME);


  // =================================================
  // STEP 4: SERVO SCANS
  // =================================================

  bool colorFound = scanForColor();


  // =================================================
  // STEP 5: AFTER DETECTION
  // =================================================

  if (colorFound) {

    Serial.println("Color identification complete.");


    // Keep color on LCD

    delay(2000);


    // Return servo to starting position

    scannerServo.write(0);

    delay(1000);
  }


  // =================================================
  // STEP 6: CONTINUE
  // =================================================

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Next position");

  lcd.setCursor(0, 1);
  lcd.print("Moving...");


  delay(500);


  // Loop repeats
}