PROJECT DOCUMENTATION – ARDUINO TFT CALCULATOR

1. Introduction

The Arduino TFT Calculator is an interactive electronic calculator developed using an Arduino UNO and a 2.4-inch TFT touchscreen. It allows users to enter numbers and perform basic arithmetic operations through a graphical interface.

2. System Architecture

The Arduino UNO acts as the main processing unit. The TFT display provides the graphical interface and detects user touch inputs. The Arduino processes the selected numbers and mathematical operations and displays the final result.

3. Working Procedure

1. Power on the calculator.
2. The TFT display initializes and shows the calculator interface.
3. Touch the numerical buttons to enter the first number.
4. Select an arithmetic operation.
5. Enter the second number.
6. Press the equals button.
7. The Arduino calculates and displays the result.
8. Press Clear to begin a new calculation.

4. Main Functional Units

Processing Unit: Arduino UNO performs mathematical calculations.

Display Unit: The 2.4-inch TFT displays numbers, buttons and results.

Input Unit: The touchscreen detects the user's selections.

Software Unit: Arduino program manages touch input, arithmetic operations and screen updates.

5. Hardware Connections

For a common MCUFRIEND-compatible TFT shield:

- The TFT shield mounts directly onto the Arduino UNO.
- Display and touchscreen signals use the shield's pin connections.
- No separate jumper wires may be required.

The exact pin arrangement depends on the display model and controller.

6. Software Requirements

- Arduino IDE
- MCUFRIEND_kbv library
- Adafruit GFX library
- TouchScreen library

7. Testing

- Check TFT display initialization.
- Verify touchscreen response.
- Test numerical buttons.
- Test addition, subtraction, multiplication and division.
- Test decimal input.
- Test the Clear button.
- Verify division-by-zero handling.

8. Safety and Precautions

- Confirm the TFT controller and operating voltage.
- Avoid connecting unknown display pins directly to power.
- Use the correct display driver library.
- Calibrate touchscreen coordinates before use.
- Ensure the shield is correctly aligned with the Arduino UNO pins.

9. Limitations

The calculator is designed for basic arithmetic operations. Its accuracy and touchscreen response depend on the display hardware and calibration settings.

10. Conclusion

The project demonstrates the practical application of Arduino programming, touchscreen technology and mathematical processing to develop an interactive calculator for STEM education.