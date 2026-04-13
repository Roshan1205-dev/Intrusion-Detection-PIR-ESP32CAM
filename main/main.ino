#include <LiquidCrystal.h>

// ---------- LCD setup ----------
LiquidCrystal lcd(11, 12, A3, A4, A5, A0);

// ---------- Ultrasonic pins ----------
#define TRIG_PIN    10
#define ECHO_PIN    8

// ---------- Button pins ----------
#define BTN_INCREASE  13
#define BTN_DECREASE  A2
#define BTN_SET       A1
#define BTN_ACC       9
#define BTN_CANCEL    7

// ---------- System constants ----------
#define MAX_SPEED        100
#define MIN_SPEED        0
#define SPEED_STEP       5

#define SAFE_DISTANCE_HIGH  35   // hysteresis upper
#define SAFE_DISTANCE_LOW   25   // hysteresis lower
#define STOP_DISTANCE       10

#define ACC_INTERVAL     200
#define DEBOUNCE_DELAY   200

// ---------- Mode definitions ----------
#define MODE_NORMAL   0
#define MODE_CRUISE   1
#define MODE_ACC      2

// ---------- Global variables ----------
int  currentSpeed   = 0;
int  cruiseSpeed    = 0;
int  currentMode    = MODE_NORMAL;

long lastAccTime    = 0;
long lastBtnTime    = 0;

long currentDistance = 999;

// ============================================================
//  SETUP
// ============================================================
void setup() {
  pinMode(BTN_INCREASE, INPUT);
  pinMode(BTN_DECREASE, INPUT);
  pinMode(BTN_SET,      INPUT);
  pinMode(BTN_ACC,      INPUT);
  pinMode(BTN_CANCEL,   INPUT);

  // OPTIONAL (better stability):
  // pinMode(BTN_INCREASE, INPUT_PULLUP);
  // pinMode(BTN_DECREASE, INPUT_PULLUP);
  // pinMode(BTN_SET,      INPUT_PULLUP);
  // pinMode(BTN_ACC,      INPUT_PULLUP);
  // pinMode(BTN_CANCEL,   INPUT_PULLUP);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("  ACC System  ");
  lcd.setCursor(0, 1);
  lcd.print("  Starting... ");
  delay(1500);

  Serial.begin(9600);
}

// ============================================================
//  MAIN LOOP
// ============================================================
void loop() {
  handleButtons();

  if (currentMode == MODE_CRUISE) {
    smoothAdjust(cruiseSpeed);
  }

  if (currentMode == MODE_ACC) {
    handleACC();
  }

  updateDisplay();
  delay(50);
}

// ============================================================
//  BUTTON HANDLING
// ============================================================
void handleButtons() {
  if (millis() - lastBtnTime < DEBOUNCE_DELAY) return;

  if (digitalRead(BTN_CANCEL) == HIGH) {
    currentMode  = MODE_NORMAL;
    currentSpeed = 0;
    cruiseSpeed  = 0;
    lastBtnTime  = millis();
    return;
  }

  if (digitalRead(BTN_SET) == HIGH) {
    if (currentSpeed > 0) {
      currentMode = MODE_CRUISE;
      cruiseSpeed = currentSpeed;
    }
    lastBtnTime = millis();
    return;
  }

  if (digitalRead(BTN_ACC) == HIGH) {
    if (currentSpeed > 0) {
      currentMode = MODE_ACC;
      cruiseSpeed = currentSpeed;
    }
    lastBtnTime = millis();
    return;
  }

  if (digitalRead(BTN_INCREASE) == HIGH) {
    if (currentMode != MODE_ACC) {
      currentSpeed = min(currentSpeed + SPEED_STEP, MAX_SPEED);
      if (currentMode == MODE_CRUISE) cruiseSpeed = currentSpeed;
    }
    lastBtnTime = millis();
    return;
  }

  if (digitalRead(BTN_DECREASE) == HIGH) {
    if (currentMode != MODE_ACC) {
      currentSpeed = max(currentSpeed - SPEED_STEP, MIN_SPEED);
      if (currentMode == MODE_CRUISE) cruiseSpeed = currentSpeed;
      if (currentSpeed == 0) currentMode = MODE_NORMAL;
    }
    lastBtnTime = millis();
    return;
  }
}

// ============================================================
//  ACC LOGIC (Improved with hysteresis + smooth control)
// ============================================================
void handleACC() {
  if (millis() - lastAccTime < ACC_INTERVAL) return;
  lastAccTime = millis();

  currentDistance = getDistance();

  Serial.print("Distance: ");
  Serial.print(currentDistance);
  Serial.println(" cm");

  if (currentDistance <= STOP_DISTANCE) {
    smoothAdjust(0);
  }
  else if (currentDistance < SAFE_DISTANCE_LOW) {
    smoothAdjust(currentSpeed - SPEED_STEP);
  }
  else if (currentDistance > SAFE_DISTANCE_HIGH) {
    smoothAdjust(cruiseSpeed);
  }
  // Between LOW and HIGH → maintain speed (no oscillation)
}

// ============================================================
//  SMOOTH SPEED CONTROL
// ============================================================
void smoothAdjust(int targetSpeed) {
  targetSpeed = constrain(targetSpeed, MIN_SPEED, MAX_SPEED);

  if (currentSpeed < targetSpeed) currentSpeed++;
  else if (currentSpeed > targetSpeed) currentSpeed--;
}

// ============================================================
//  ULTRASONIC DISTANCE (optimized)
// ============================================================
long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 20000); // reduced timeout
  long distance = (duration * 0.034) / 2;

  if (distance == 0) return 999;
  return distance;
}

// ============================================================
//  LCD DISPLAY (no flicker)
// ============================================================
void updateDisplay() {
  lcd.setCursor(0, 0);

  if (currentMode == MODE_NORMAL)
    lcd.print("Mode: Normal   ");
  else if (currentMode == MODE_CRUISE)
    lcd.print("Mode: Cruise   ");
  else
    lcd.print("Mode: ACC      ");

  lcd.setCursor(0, 1);

  if (currentMode == MODE_ACC) {
    lcd.print("S:");
    lcd.print(currentSpeed);
    lcd.print(" D:");

    if (currentDistance == 999)
      lcd.print("--   ");
    else {
      lcd.print(currentDistance);
      lcd.print("cm ");
    }
  } else {
    lcd.print("Speed:");
    lcd.print(currentSpeed);
    lcd.print(" km/h ");
  }
}