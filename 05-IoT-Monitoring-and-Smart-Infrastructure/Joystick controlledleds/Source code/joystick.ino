
/*
  FIVE LED JOYSTICK CONTROL
  Board: Arduino Nano

  Centre calibration:
  X = 785
  Y = 785
*/

#define JOY_X A0
#define JOY_Y A1

#define LED_UP     2
#define LED_RIGHT  3
#define LED_LEFT   4
#define LED_MIDDLE 5
#define LED_DOWN   6

#define CENTER_X 785
#define CENTER_Y 785

#define DEAD_ZONE 120

void allLEDsOFF() {
  digitalWrite(LED_UP, LOW);
  digitalWrite(LED_RIGHT, LOW);
  digitalWrite(LED_LEFT, LOW);
  digitalWrite(LED_MIDDLE, LOW);
  digitalWrite(LED_DOWN, LOW);
}

void setup() {

  pinMode(LED_UP, OUTPUT);
  pinMode(LED_RIGHT, OUTPUT);
  pinMode(LED_LEFT, OUTPUT);
  pinMode(LED_MIDDLE, OUTPUT);
  pinMode(LED_DOWN, OUTPUT);

  Serial.begin(9600);

  allLEDsOFF();
}

void loop() {

  int xValue = analogRead(JOY_X);
  int yValue = analogRead(JOY_Y);

  int dx = xValue - CENTER_X;
  int dy = yValue - CENTER_Y;

  allLEDsOFF();

  // Centre position
  if (abs(dx) <= DEAD_ZONE &&
      abs(dy) <= DEAD_ZONE) {

    digitalWrite(LED_MIDDLE, HIGH);
  }

  // Horizontal movement
  else if (abs(dx) >= abs(dy)) {

    if (dx > DEAD_ZONE) {
      digitalWrite(LED_RIGHT, HIGH);
    }
    else if (dx < -DEAD_ZONE) {
      digitalWrite(LED_LEFT, HIGH);
    }
  }

  // Vertical movement
  else {

    if (dy > DEAD_ZONE) {
      digitalWrite(LED_UP, HIGH);
    }
    else if (dy < -DEAD_ZONE) {
      digitalWrite(LED_DOWN, HIGH);
    }
  }

  Serial.print("X: ");
  Serial.print(xValue);

  Serial.print(" | Y: ");
  Serial.print(yValue);

  Serial.print(" | DX: ");
  Serial.print(dx);

  Serial.print(" | DY: ");
  Serial.println(dy);

  delay(50);
}
