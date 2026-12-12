
const int sensorPin = 2;
const int ledPin = 3;
const int buzzerPin = 4;

void setup() {
  pinMode(sensorPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  digitalWrite(ledPin, LOW);
  digitalWrite(buzzerPin, LOW);

  Serial.begin(9600);
  Serial.println("KY-036 TOUCH SENSOR READY");
}

void loop() {

  int sensorValue = digitalRead(sensorPin);

  if (sensorValue == HIGH) {

    // Finger touching sensor
    digitalWrite(ledPin, HIGH);
    digitalWrite(buzzerPin, HIGH);

    Serial.println("TOUCH DETECTED!");

  }
  else {

    // No touch
    digitalWrite(ledPin, LOW);
    digitalWrite(buzzerPin, LOW);

    Serial.println("NO TOUCH DETECTED");

  }

  delay(100);
}
