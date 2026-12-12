#include <Adafruit_GFX.h>
#include <MCUFRIEND_kbv.h>
#include <TouchScreen.h>
#include <math.h>

MCUFRIEND_kbv tft;

// Common MCUFRIEND touchscreen shield pin configuration.
// Confirm these against your particular display.
#define YP A3
#define XM A2
#define YM 9
#define XP 8

TouchScreen ts = TouchScreen(XP, YP, XM, YM, 300);

// Touch calibration values: these are starting values only.
// Calibrate your own display if touch positions are inaccurate.
#define TS_MINX 120
#define TS_MAXX 900
#define TS_MINY 70
#define TS_MAXY 920

#define MINPRESSURE 200
#define MAXPRESSURE 1000

#define BLACK   0x0000
#define WHITE   0xFFFF
#define BLUE    0x001F
#define CYAN    0x07FF
#define GREEN   0x07E0
#define RED     0xF800
#define GREY    0x8410
#define YELLOW  0xFFE0

String inputNumber = "";
double firstNumber = 0;
char currentOperator = 0;
bool operatorSelected = false;
bool resultShown = false;

const char *keys[4][4] = {
  {"7", "8", "9", "/"},
  {"4", "5", "6", "*"},
  {"1", "2", "3", "-"},
  {"C", "0", ".", "+"}
};

void setup() {
  Serial.begin(9600);

  uint16_t ID = tft.readID();

  // Some shields return this fallback ID.
  if (ID == 0xD3D3) {
    ID = 0x9486;
  }

  tft.begin(ID);
  tft.setRotation(1);

  drawCalculator();
}

void loop() {
  TSPoint p = ts.getPoint();

  // Restore shared display/touch pins after reading touch.
  pinMode(XM, OUTPUT);
  pinMode(YP, OUTPUT);

  if (p.z > MINPRESSURE && p.z < MAXPRESSURE) {

    // Mapping may need adjustment for your screen orientation.
    int x = map(p.y, TS_MINY, TS_MAXY, 0, tft.width());
    int y = map(p.x, TS_MINX, TS_MAXX, 0, tft.height());

    x = constrain(x, 0, tft.width() - 1);
    y = constrain(y, 0, tft.height() - 1);

    handleTouch(x, y);

    delay(220); // Simple touch debounce
  }
}

void drawCalculator() {
  tft.fillScreen(BLACK);

  tft.drawRect(2, 2, 316, 236, CYAN);

  tft.setTextColor(CYAN);
  tft.setTextSize(2);
  tft.setCursor(75, 8);
  tft.print("TFT CALCULATOR");

  drawDisplay();
  drawKeys();
}

void drawDisplay() {
  tft.fillRect(10, 35, 300, 42, WHITE);
  tft.drawRect(10, 35, 300, 42, CYAN);

  tft.setTextColor(BLACK);
  tft.setTextSize(3);
  tft.setCursor(18, 45);

  String shown = inputNumber;
  if (shown.length() == 0) {
    shown = "0";
  }

  if (shown.length() > 15) {
    shown = shown.substring(0, 15);
  }

  tft.print(shown);
}

void drawKeys() {
  int startX = 10;
  int startY = 85;
  int keyW = 72;
  int keyH = 25;
  int gap = 5;

  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 4; c++) {

      int x = startX + c * (keyW + gap);
      int y = startY + r * 29;

      uint16_t colour = BLUE;

      if (keys[r][c][0] == 'C') colour = RED;
      if (keys[r][c][0] == '+' ||
          keys[r][c][0] == '-' ||
          keys[r][c][0] == '*' ||
          keys[r][c][0] == '/') {
        colour = GREEN;
      }

      tft.fillRoundRect(x, y, keyW, keyH, 4, colour);
      tft.drawRoundRect(x, y, keyW, keyH, 4, WHITE);

      tft.setTextColor(WHITE);
      tft.setTextSize(2);
      tft.setCursor(x + 27, y + 5);
      tft.print(keys[r][c]);
    }
  }

  // Equals button
  tft.fillRoundRect(10, 205, 300, 28, YELLOW);
  tft.drawRoundRect(10, 205, 300, 28, WHITE);

  tft.setTextColor(BLACK);
  tft.setTextSize(2);
  tft.setCursor(145, 211);
  tft.print("=");
}

void handleTouch(int x, int y) {
  // Equals button
  if (y >= 205 && y <= 233 && x >= 10 && x <= 310) {
    calculateResult();
    return;
  }

  int startX = 10;
  int startY = 85;
  int keyW = 72;
  int keyH = 25;
  int gap = 5;

  if (y < startY || y > 202) return;

  int col = (x - startX) / (keyW + gap);
  int row = (y - startY) / 29;

  if (col < 0 || col > 3 || row < 0 || row > 3) return;

  int localX = (x - startX) % (keyW + gap);
  int localY = (y - startY) % 29;

  if (localX > keyW || localY > keyH) return;

  char key = keys[row][col][0];

  if (key == 'C') {
    clearCalculator();
  }
  else if (key >= '0' && key <= '9') {
    if (resultShown) {
      clearCalculator();
    }

    if (inputNumber.length() < 12) {
      inputNumber += key;
    }
  }
  else if (key == '.') {
    if (resultShown) {
      clearCalculator();
    }

    if (inputNumber.indexOf('.') == -1 &&
        inputNumber.length() < 12) {
      if (inputNumber.length() == 0) {
        inputNumber = "0";
      }
      inputNumber += '.';
    }
  }
  else {
    if (inputNumber.length() == 0) return;

    firstNumber = inputNumber.toDouble();
    currentOperator = key;
    operatorSelected = true;
    resultShown = false;
    inputNumber = "";
  }

  drawDisplay();
}

void calculateResult() {
  if (!operatorSelected || inputNumber.length() == 0) return;

  double secondNumber = inputNumber.toDouble();
  double answer = 0;

  switch (currentOperator) {
    case '+':
      answer = firstNumber + secondNumber;
      break;

    case '-':
      answer = firstNumber - secondNumber;
      break;

    case '*':
      answer = firstNumber * secondNumber;
      break;

    case '/':
      if (secondNumber == 0) {
        inputNumber = "Error";
        operatorSelected = false;
        resultShown = true;
        drawDisplay();
        return;
      }
      answer = firstNumber / secondNumber;
      break;

    default:
      return;
  }

  if (isnan(answer) || isinf(answer)) {
    inputNumber = "Error";
  } else {
    inputNumber = formatNumber(answer);
  }

  operatorSelected = false;
  resultShown = true;
  drawDisplay();
}

String formatNumber(double value) {
  String result = String(value, 6);

  while (result.indexOf('.') >= 0 &&
         result.endsWith("0")) {
    result.remove(result.length() - 1);
  }

  if (result.endsWith(".")) {
    result.remove(result.length() - 1);
  }

  if (result == "-0") result = "0";

  return result;
}

void clearCalculator() {
  inputNumber = "";
  firstNumber = 0;
  currentOperator = 0;
  operatorSelected = false;
  resultShown = false;

  drawDisplay();
}