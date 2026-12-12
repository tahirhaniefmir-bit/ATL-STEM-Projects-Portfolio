const int IN1 = 2;
const int IN2 = 3;
const int ENA = 5;
const int buzzer = 4;

int motorSpeed = 128;  // Initial speed: 50%
bool motorRunning = false;

String command = "";
unsigned long lastByteTime = 0;

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(buzzer, OUTPUT);

  stopMotor();

  Serial.begin(9600);
  beep();

  // Ready for Bluetooth commands
}

void loop() {
  while (Serial.available() > 0) {
    char c = Serial.read();

    if (c == '\n' || c == '\r') {
      if (command.length() > 0) {
        processCommand(command);
        command = "";
      }
    } else if (c >= 32 && c <= 126) {
      command += c;
      lastByteTime = millis();

      if (command.length() > 40) {
        command = "";
      }
    }
  }

  // Supports apps that send commands without line endings
  if (command.length() > 0 &&
      millis() - lastByteTime >= 150) {
    processCommand(command);
    command = "";
  }
}

void processCommand(String cmd) {
  cmd.trim();
  cmd.toLowerCase();

  Serial.print("Received: ");
  Serial.println(cmd);

  if (cmd == "start" || cmd == "y") {
    motorRunning = true;
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    applySpeed();
    beep();
  }
  else if (cmd == "forward" || cmd == "f") {
    motorRunning = true;
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    applySpeed();
    beep();
  }
  else if (cmd == "reverse" || cmd == "backward" ||
           cmd == "back" || cmd == "r" || cmd == "g") {
    motorRunning = true;
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    applySpeed();
    beep();
  }
  else if (cmd == "stop" || cmd == "s") {
    stopMotor();
    beep();
  }
  else if (cmd == "50" || cmd == "speed50" ||
           cmd == "speed 50" || cmd == "fifty") {
    setSpeedPercent(50);
  }
  else if (cmd == "75" || cmd == "speed75" ||
           cmd == "speed 75" || cmd == "seventy five") {
    setSpeedPercent(75);
  }
  else if (cmd == "90" || cmd == "speed90" ||
           cmd == "speed 90" || cmd == "ninety") {
    setSpeedPercent(90);
  }
  else if (cmd == "increase" || cmd == "faster" ||
           cmd == "u") {
    motorSpeed = min(255, motorSpeed + 26);
    applySpeed();
    beep();
  }
  else if (cmd == "decrease" || cmd == "slower" ||
           cmd == "d") {
    motorSpeed = max(0, motorSpeed - 26);

    if (motorSpeed == 0) {
      stopMotor();
    } else {
      applySpeed();
    }
    beep();
  }
  else {
    Serial.println("Unknown command");
  }
}

void setSpeedPercent(int percent) {
  motorSpeed = map(percent, 0, 100, 0, 255);
  applySpeed();
  beep();
}

void applySpeed() {
  analogWrite(ENA, motorRunning ? motorSpeed : 0);
}

void stopMotor() {
  motorRunning = false;
  analogWrite(ENA, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
}

void beep() {
  tone(buzzer, 2000, 100);
  delay(120);
  noTone(buzzer);
}