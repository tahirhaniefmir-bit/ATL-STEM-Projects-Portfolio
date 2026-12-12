/*
  Arduino-Powered Calculator
  Board: Arduino UNO
  Input: 4x4 matrix keypad
  Output: 16x2 I2C LCD (default address 0x27)

  Key map:
    A = addition, B = subtraction, C = multiplication, D = division
    * = clear, # = calculate
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

#define LCD_ADDRESS 0x27
#define LCD_COLUMNS 16
#define LCD_ROWS 2

LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLUMNS, LCD_ROWS);

const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

// Keypad row pins: R1-R4; column pins: C1-C4.
byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

String firstNumber = "";
String secondNumber = "";
char operation = '\0';
bool enteringSecond = false;
bool calculationDone = false;

const byte MAX_INPUT_LENGTH = 12;

void showPrompt() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Arduino Calc");
  lcd.setCursor(0, 1);
  lcd.print("Enter number");
}

void showExpression() {
  lcd.clear();
  lcd.setCursor(0, 0);

  String expression = firstNumber;
  if (operation != '\0') {
    expression += " ";
    expression += operation;
    expression += " ";
    expression += secondNumber;
  }

  // Keep the most recent characters visible on the 16-character line.
  if (expression.length() > LCD_COLUMNS) {
    expression = expression.substring(expression.length() - LCD_COLUMNS);
  }
  lcd.print(expression);
  lcd.setCursor(0, 1);
  if (operation == '\0') {
    lcd.print("A:+ B:- C:* D:/");
  } else {
    lcd.print("#=  *=Clear");
  }
}

bool appendDigit(String &number, char key) {
  if (number.length() >= MAX_INPUT_LENGTH) return false;

  if (key == '.') {
    if (number.indexOf('.') >= 0) return false;
    if (number.length() == 0) number = "0";
  }

  number += key;
  return true;
}

void clearCalculator() {
  firstNumber = "";
  secondNumber = "";
  operation = '\0';
  enteringSecond = false;
  calculationDone = false;
  showPrompt();
}

void displayResult(double result) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Result:");
  lcd.setCursor(0, 1);

  if (isnan(result) || isinf(result)) {
    lcd.print("Math error");
  } else {
    // Limit displayed precision to avoid overflowing the LCD.
    char output[17];
    dtostrf(result, 1, 4, output);
    String resultText(output);
    resultText.trim();
    if (resultText.length() > LCD_COLUMNS) {
      resultText = resultText.substring(0, LCD_COLUMNS);
    }
    lcd.print(resultText);
  }

  calculationDone = true;
}

void calculate() {
  if (firstNumber.length() == 0 || secondNumber.length() == 0 ||
      operation == '\0') {
    lcd.clear();
    lcd.print("Incomplete input");
    delay(900);
    showExpression();
    return;
  }

  double a = firstNumber.toFloat();
  double b = secondNumber.toFloat();
  double result = 0.0;

  switch (operation) {
    case 'A': result = a + b; break;
    case 'B': result = a - b; break;
    case 'C': result = a * b; break;
    case 'D':
      if (b == 0.0) {
        lcd.clear();
        lcd.print("Error: divide");
        lcd.setCursor(0, 1);
        lcd.print("by zero");
        calculationDone = true;
        return;
      }
      result = a / b;
      break;
    default: return;
  }

  displayResult(result);
}

void setup() {
  lcd.init();
  lcd.backlight();
  clearCalculator();
}

void loop() {
  char key = keypad.getKey();
  if (!key) return;

  if (key == '*') {
    clearCalculator();
    return;
  }

  if (calculationDone) {
    // A fresh digit or decimal starts a new calculation.
    if ((key >= '0' && key <= '9') || key == '.') {
      clearCalculator();
    } else {
      return;
    }
  }

  if ((key >= '0' && key <= '9') || key == '.') {
    if (enteringSecond) {
      appendDigit(secondNumber, key);
    } else {
      appendDigit(firstNumber, key);
    }
    showExpression();
    return;
  }

  if (key == 'A' || key == 'B' || key == 'C' || key == 'D') {
    if (firstNumber.length() > 0 && operation == '\0') {
      operation = key;
      enteringSecond = true;
      showExpression();
    }
    return;
  }

  if (key == '#') {
    calculate();
  }
}
