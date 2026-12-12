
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
