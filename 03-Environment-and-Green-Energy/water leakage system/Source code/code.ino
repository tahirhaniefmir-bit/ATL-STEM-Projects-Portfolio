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