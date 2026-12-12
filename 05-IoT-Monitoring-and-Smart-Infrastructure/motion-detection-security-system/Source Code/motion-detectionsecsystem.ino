/*
  SMART MOTION DETECTION SECURITY SYSTEM
  ER. TAHIR INSIGHTS

  Arduino UNO + PIR + Relay + Buzzer + LED
*/

const int pirPin = 9;
const int relayPin = 10;
const int buzzerPin = 2;
const int ledPin = 7;

// Most 5V relay modules are active LOW
const int RELAY_ON = LOW;
const int RELAY_OFF = HIGH;

void setup() {

  pinMode(pirPin, INPUT);
  pinMode(relayPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);

  // Initial safe condition
  digitalWrite(relayPin, RELAY_OFF);
  digitalWrite(buzzerPin, LOW);
  digitalWrite(ledPin, LOW);

  Serial.begin(9600);

  Serial.println("SMART MOTION DETECTOR");
  Serial.println("System Initializing...");

  // PIR sensor stabilization
  delay(30000);

  Serial.println("System Ready!");
  Serial.println("Monitoring Area...");
}

void loop() {

  int motion = digitalRead(pirPin);

  if (motion == HIGH) {

    Serial.println("WARNING! MOTION DETECTED!");

    // Activate security system
    digitalWrite(relayPin, RELAY_ON);
    digitalWrite(buzzerPin, HIGH);
    digitalWrite(ledPin, HIGH);

  }

  else {

    Serial.println("AREA SAFE - NO MOTION");

    // Deactivate security system
    digitalWrite(relayPin, RELAY_OFF);
    digitalWrite(buzzerPin, LOW);
    digitalWrite(ledPin, LOW);

  }

  delay(200);
}