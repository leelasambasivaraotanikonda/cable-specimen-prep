# cable-specimen-prep
Arduino Uno simulation in Wokwi of an automated cable specimen preparation system with selectable length, diameter-based blade control, lid interlock and emergency stop. 
# Automated Cable Specimen Preparation System (Simulation)
## Live Simulation
[Run it on Wokwi] https://wokwi.com/projects/484358176099175425

A Wokwi simulation based on SIH 2026 Problem Statement 26030. It is a concept demo, not an IS-compliant machine.

## Features
- Preset (100, 200, 300 mm) or custom length (30-999 mm)
- Diameter-based blade angle (potentiometer stands in for the sensor)
- Feed, strip, cut and specimen count
- Lid interlock and emergency stop logic

## Components
Arduino Uno, 4x4 keypad, 16x2 I2C LCD, A4988 driver, stepper motor,
2 servos, potentiometer, slide switch, push button, buzzer

## Connections
| Part | Arduino pin |
|---|---|
| Keypad R1-R4 | 9, 8, 7, 6 |
| Keypad C1-C4 | 5, 4, 3, 2 |
| A4988 STEP, DIR | 10, 11 |
| Blade servo, cutter servo | 12, 13 |
| Potentiometer | A0 |
| Lid switch, E-stop | A1, A2 |
| Buzzer | A3 |
| LCD SDA, SCL | A4, A5 |

## Libraries
Keypad, LiquidCrystal I2C, Servo

## How to Run
1. Create an Arduino Uno project on wokwi.com.
2. Paste in `sketch.ino` and `diagram.json`.
3. Add the libraries in Library Manager.
4. Press Play, then A, B, C or D.

## Test Results
- 100 mm and 150 mm cycles completed with the expected motor steps.
- Diameter range 1.5-10.0 mm gave blade angles of 120-40 degrees.

## Limitations
- Mechanical cutting, roller slip and insulation removal are not simulated.
- Blade angles are uncalibrated demo values.
- Real hardware needs separate motor power and a hardware E-stop.

## Future Scope
Real diameter sensor, rotating blade, specimen ejection and waste collection.
