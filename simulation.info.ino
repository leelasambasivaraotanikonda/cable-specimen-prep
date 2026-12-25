// Cable specimen preparation - Wokwi simulation (Arduino Uno)
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <Servo.h>

const byte STEP_PIN = 10, DIR_PIN = 11, BLADE_PIN = 12, CUTTER_PIN = 13;
const byte POT_PIN = A0, LID_PIN = A1, ESTOP_PIN = A2, BUZZ_PIN = A3;

const float STEPS_PER_MM = 200.0 / (PI * 20.0);  // 200 steps, 20 mm roller
const int STRIP_MM = 20;                         // demo strip length
const int OPEN_ANGLE = 0, CUT_ANGLE = 150;

char keys[4][4] = {{'1','2','3','A'},{'4','5','6','B'},{'7','8','9','C'},{'*','0','#','D'}};
byte rowPins[4] = {9, 8, 7, 6};
byte colPins[4] = {5, 4, 3, 2};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, 4, 4);
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo blade, cutter;

int count = 0;
bool custom = false;
long entry = 0;

void show(const String &a, const String &b) {
  lcd.clear();
  lcd.print(a);
  lcd.setCursor(0, 1);
  lcd.print(b);
  Serial.println(a + " | " + b);
}

void home() {
  custom = false;
  entry = 0;
  show("A:100 B:200 mm", "C:300 D:Custom");
}

bool safe() {
  return digitalRead(LID_PIN) == LOW && digitalRead(ESTOP_PIN) == HIGH;
}

bool pauseSafe(unsigned long ms) {
  unsigned long start = millis();
  while (millis() - start < ms) if (!safe()) return false;
  return true;
}

bool feed(int mm) {
  digitalWrite(DIR_PIN, HIGH);
  long steps = lround(mm * STEPS_PER_MM);
  for (long i = 0; i < steps; i++) {
    if (!safe()) return false;
    digitalWrite(STEP_PIN, HIGH);
    delayMicroseconds(2000);
    digitalWrite(STEP_PIN, LOW);
    delayMicroseconds(2000);
  }
  return true;
}

bool stroke(Servo &s, int angle) {
  s.write(angle);
  if (!pauseSafe(800)) return false;
  s.write(OPEN_ANGLE);
  return pauseSafe(500);
}

void fault() {
  blade.write(OPEN_ANGLE);
  cutter.write(OPEN_ANGLE);
  tone(BUZZ_PIN, 1000);
  show("STOPPED!", "Fix, then press *");
  while (!(keypad.getKey() == '*' && safe())) {}
  noTone(BUZZ_PIN);
  home();
}

void runCycle(int length) {
  if (!safe()) { fault(); return; }
  // Pot stands in for the diameter sensor: 1.5 to 10.0 mm
  int dia10 = map(analogRead(POT_PIN), 0, 1023, 15, 100);
  // Thicker cable -> blade closes less (demo calibration)
  int depth = map(dia10, 15, 100, 120, 40);
  show("Dia " + String(dia10 / 10.0, 1) + " mm", "Blade " + String(depth) + " deg");
  if (!pauseSafe(1500)) { fault(); return; }

  show("Feeding...", "Length " + String(length) + " mm");
  if (!feed(STRIP_MM)) { fault(); return; }
  show("Stripping...", "");
  if (!stroke(blade, depth)) { fault(); return; }
  show("Feeding...", "");
  if (!feed(length - STRIP_MM)) { fault(); return; }
  show("Cutting...", "");
  if (!stroke(cutter, CUT_ANGLE)) { fault(); return; }

  count++;
  show("Specimen ready", "Total: " + String(count));
  tone(BUZZ_PIN, 2000, 200);
  delay(2000);
  home();
}

void setup() {
  Serial.begin(9600);
  pinMode(STEP_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);
  pinMode(LID_PIN, INPUT_PULLUP);
  pinMode(ESTOP_PIN, INPUT_PULLUP);
  blade.attach(BLADE_PIN);
  cutter.attach(CUTTER_PIN);
  blade.write(OPEN_ANGLE);
  cutter.write(OPEN_ANGLE);
  lcd.init();
  lcd.backlight();
  home();
}

void loop() {
  if (digitalRead(ESTOP_PIN) == LOW) { fault(); return; }
  char k = keypad.getKey();
  if (!k) return;
  if (k == '*') home();
  else if (!custom) {
    if (k == 'A') runCycle(100);
    else if (k == 'B') runCycle(200);
    else if (k == 'C') runCycle(300);
    else if (k == 'D') { custom = true; show("Length 30-999:", "# to start"); }
  } else if (k >= '0' && k <= '9' && entry < 100) {
    entry = entry * 10 + (k - '0');
    show("Length (mm):", String(entry));
  } else if (k == '#') {
    if (entry >= 30) runCycle(entry);
    else { show("Minimum 30 mm", ""); delay(1500); home(); }
  }
}