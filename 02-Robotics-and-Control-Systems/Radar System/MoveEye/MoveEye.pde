import processing.serial.*;

Serial myPort;

float radarAngle = 0;
float radarDistance = 400;

boolean targetDetected = false;

final int MAX_DISTANCE = 100;

void setup() {

  size(1000, 700);

  println(Serial.list());

  // CHANGE THIS NUMBER AFTER CHECKING THE CONSOLE
  // Example:
  // COM5 = Serial.list()[2]
  
  myPort = new Serial(this, Serial.list()[0], 9600);

  myPort.bufferUntil('\n');

  smooth();
}

void draw() {

  background(0);

  // Move origin to bottom center
  translate(width / 2, height - 50);

  drawRadar();
  drawTarget();
  drawScanner();
}


// =====================================
// RECEIVE DATA FROM ARDUINO
// =====================================

void serialEvent(Serial port) {

  String data = port.readStringUntil('\n');

  if (data != null) {

    data = trim(data);

    String[] values = split(data, ',');

    if (values.length == 2) {

      radarAngle = float(values[0]);
      radarDistance = float(values[1]);

      if (radarDistance <= 25) {
        targetDetected = true;
      } else {
        targetDetected = false;
      }
    }
  }
}


// =====================================
// RADAR
// =====================================

void drawRadar() {

  stroke(0, 255, 0);
  strokeWeight(2);
  noFill();

  // Radar circles
  ellipse(0, 0, 200, 200);
  ellipse(0, 0, 400, 400);
  ellipse(0, 0, 600, 600);
  ellipse(0, 0, 800, 800);

  // Horizontal line
  line(-400, 0, 400, 0);

  // Vertical center
  line(0, 0, 0, -400);

  // 30° lines
  line(0, 0, -346, -200);
  line(0, 0, 346, -200);

  // 60° lines
  line(0, 0, -200, -346);
  line(0, 0, 200, -346);

  // Center
  fill(0, 255, 0);
  noStroke();
  ellipse(0, 0, 10, 10);

  // Distance labels
  fill(0, 255, 0);
  textSize(16);

  text("25 cm", 10, -100);
  text("50 cm", 10, -200);
  text("75 cm", 10, -300);
  text("100 cm", 10, -400);

  // Title
  textSize(25);
  text("ARDUINO RADAR", -100, 40);
}


// =====================================
// SCANNING LINE
// =====================================

void drawScanner() {

  float r = 400;

  float x = r * cos(radians(180 - radarAngle));
  float y = -r * sin(radians(180 - radarAngle));

  if (targetDetected) {
    stroke(255, 0, 0);
  } else {
    stroke(0, 255, 0);
  }

  strokeWeight(4);

  line(0, 0, x, y);
}


// =====================================
// TARGET
// =====================================

void drawTarget() {

  if (radarDistance <= 25 && radarDistance > 0) {

    float r = map(
      radarDistance,
      0,
      MAX_DISTANCE,
      0,
      400
    );

    float x = r * cos(radians(180 - radarAngle));
    float y = -r * sin(radians(180 - radarAngle));

    // Red target
    fill(255, 0, 0);
    noStroke();

    ellipse(x, y, 25, 25);

    // Red ring
    noFill();
    stroke(255, 0, 0);
    strokeWeight(3);

    ellipse(x, y, 45, 45);

    // Target label
    fill(255, 0, 0);
    textSize(18);

    text(
      "TARGET " + int(radarDistance) + " cm",
      x + 20,
      y
    );
  }
}
