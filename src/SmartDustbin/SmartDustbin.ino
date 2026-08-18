/*
====================================================================
 SMART DUSTBIN - Industry-Oriented Embedded Systems Project
--------------------------------------------------------------------
 Platform : Arduino UNO (port to ESP32: change pins + use LED_BUILTIN)
 Author   : <Your Name>
 Date     : <Date>

 FEATURES
  1. Automatic lid opening using an ultrasonic sensor (hand/object)
  2. Waste-level monitoring using a second ultrasonic sensor
  3. Fill-percentage calculation
  4. Full-bin alert: buzzer + red LED (at FULL_THRESHOLD_PERCENT)
  5. Normal status shown by green LED
  6. Optional I2C LCD (16x2) display
  7. Serial monitor output for debugging

 WORKFLOW
  Object/Hand detected  ->  Lid servo OPEN -> wait -> Lid servo CLOSED
  Waste level measured  ->  Fill % computed -> if >= threshold -> alert

 HOW TO USE
  - Copy this folder (SmartDustbin) into your Arduino sketch folder.
  - Install the "Servo" library (bundled with Arduino IDE).
  - If you use the LCD, install "LiquidCrystal I2C" and uncomment
    the #define USE_LCD line below.
====================================================================
*/

#include <Servo.h>

// ======== OPTIONAL I2C LCD (16x2) ========
// Uncomment the next line ONLY if you have an I2C LCD1602 module.
// Also install the "LiquidCrystal I2C" library (Library Manager).
#define USE_LCD
#ifdef USE_LCD
  #include <LiquidCrystal_I2C.h>
  LiquidCrystal_I2C lcd(0x27, 16, 2);   // I2C address 0x27, 16 cols, 2 rows
#endif

// ======== PIN CONFIGURATION (Arduino UNO) ========
#define HAND_TRIG_PIN    9    // hand/object detection sensor - TRIG
#define HAND_ECHO_PIN    8    // hand/object detection sensor - ECHO
#define LEVEL_TRIG_PIN   7    // waste-level sensor - TRIG
#define LEVEL_ECHO_PIN   6    // waste-level sensor - ECHO
#define SERVO_PIN       10    // lid servo signal pin
#define BUZZER_PIN       5    // buzzer (active buzzer recommended)
#define GREEN_LED_PIN    4    // green LED - normal status
#define RED_LED_PIN      3    // red LED - bin full status

// ======== TUNING PARAMETERS (calibrate to your bin) ========
#define LID_OPEN_THRESHOLD_CM   20    // open lid when an object is within 20 cm
#define BIN_HEIGHT_CM           30    // distance from level sensor to bin bottom
#define FULL_THRESHOLD_PERCENT  90    // alert when bin is >= 90% full
#define LID_OPEN_DELAY_MS     3000    // lid stays open 3 s after hand moves away
#define SERVO_CLOSED_ANGLE      0     // servo angle when lid is closed
#define SERVO_OPEN_ANGLE       90     // servo angle when lid is open

// ======== GLOBAL OBJECTS & STATE ========
Servo  lidServo;
int    lidState      = 0;             // 0 = closed, 1 = open
bool   alertActive   = false;         // prevents alert message spam
bool   lidLocked     = false;         // true when bin is full -> lid stays closed
unsigned long lidOpenMillis = 0;      // millis() when the lid was opened

// ------------------------------------------------------------------
// readDistanceCM: measures distance with an HC-SR04 ultrasonic sensor
// Returns distance in cm, or -1 for an invalid / out-of-range reading.
// ------------------------------------------------------------------
float readDistanceCM(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);  // 30 ms timeout (~5 m max)
  if (duration == 0) return -1.0f;                // no echo = invalid reading

  float distanceCM = duration * 0.0343f / 2.0f;   // sound speed ~343 m/s
  if (distanceCM < 2.0f || distanceCM > 400.0f) return -1.0f;  // HC-SR04 range
  return distanceCM;
}

// ------------------------------------------------------------------
// calcFillPercent: converts the waste-level distance into a fill %
//   Fill level   = BinHeight - MeasuredDistance
//   Fill percent = (FillLevel / BinHeight) * 100
// Returns -1 for an invalid reading (so callers can ignore it).
// ------------------------------------------------------------------
float calcFillPercent(float levelDistanceCM) {
  if (levelDistanceCM < 0) return -1.0f;          // invalid reading

  float fillLevelCM = BIN_HEIGHT_CM - levelDistanceCM;
  if (fillLevelCM < 0) fillLevelCM = 0;           // clamp to 0
  float percent = (fillLevelCM / BIN_HEIGHT_CM) * 100.0f;
  if (percent > 100.0f) percent = 100.0f;         // clamp to 100
  return percent;
}

// ------------------------------------------------------------------
// updateLid: opens the lid when an object comes near, then closes it
// automatically after LID_OPEN_DELAY_MS once the object moves away.
// ------------------------------------------------------------------
void updateLid(float handDistanceCM) {
  // If the bin is full, keep the lid LOCKED closed and ignore the hand
  // sensor until the bin is emptied (fill drops below the full threshold).
  if (lidLocked) {
    if (lidState == 1) {                 // force it closed if it was open
      lidServo.write(SERVO_CLOSED_ANGLE);
      lidState = 0;
      Serial.println(F("[LID] CLOSED (bin full - locked)"));
    }
    return;                              // ignore hand detection while locked
  }

  bool objectNear = (handDistanceCM > 0) &&
                    (handDistanceCM <= LID_OPEN_THRESHOLD_CM);

  if (objectNear && lidState == 0) {              // open the lid
    lidServo.write(SERVO_OPEN_ANGLE);
    lidState = 1;
    lidOpenMillis = millis();
    Serial.println(F("[LID] OPEN"));
  }

  // close only after the delay and once the hand has moved away
  if (lidState == 1 && !objectNear &&
      (millis() - lidOpenMillis >= LID_OPEN_DELAY_MS)) {
    lidServo.write(SERVO_CLOSED_ANGLE);
    lidState = 0;
    Serial.println(F("[LID] CLOSED"));
  }
}

// ------------------------------------------------------------------
// updateAlerts: turns on red LED + buzzer when bin is full,
// otherwise green LED shows normal status.
// ------------------------------------------------------------------
void updateAlerts(float percent) {
  if (percent >= FULL_THRESHOLD_PERCENT) {
    digitalWrite(RED_LED_PIN, HIGH);
    digitalWrite(GREEN_LED_PIN, LOW);
    if (!alertActive) {
      alertActive = true;
      tone(BUZZER_PIN, 1000);   // 1 kHz beep while the bin is full
      Serial.println(F("[ALERT] BIN FULL - please empty the dustbin!"));
    }
  } else {
    digitalWrite(RED_LED_PIN, LOW);
    digitalWrite(GREEN_LED_PIN, HIGH);
    if (alertActive) {
      alertActive = false;
      noTone(BUZZER_PIN);
    }
  }
}

// ------------------------------------------------------------------
// updateDisplay: prints status to Serial Monitor and optional LCD.
// ------------------------------------------------------------------
void updateDisplay(float percent, int currentLidState) {
  Serial.print(F("Bin fill: "));
  if (percent < 0) Serial.print(F("--"));
  else Serial.print(percent);
  Serial.print(F("% | Lid: "));
  Serial.println(currentLidState ? F("OPEN") : F("CLOSED"));

  #ifdef USE_LCD
    lcd.setCursor(0, 0);
    lcd.print(F("Bin:"));
    if (percent < 0) lcd.print(F(" --%  "));
    else {
      if (percent < 10) lcd.print(F(" "));
      lcd.print(percent);
      lcd.print(F("%    "));
    }
    lcd.setCursor(0, 1);
    lcd.print(F("Lid:"));
    lcd.print(currentLidState ? F(" OPEN ") : F(" CLOSED"));
  #endif
}

// ======== SETUP ========
void setup() {
  Serial.begin(9600);
  Serial.println(F("=== SMART DUSTBIN READY ==="));

  pinMode(HAND_TRIG_PIN, OUTPUT);
  pinMode(HAND_ECHO_PIN, INPUT);
  pinMode(LEVEL_TRIG_PIN, OUTPUT);
  pinMode(LEVEL_ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);

  lidServo.attach(SERVO_PIN);
  lidServo.write(SERVO_CLOSED_ANGLE);   // start with the lid closed
  lidState = 0;

  #ifdef USE_LCD
    lcd.init();
    lcd.backlight();
    lcd.setCursor(0, 0);
    lcd.print(F("Smart Dustbin"));
    lcd.setCursor(0, 1);
    lcd.print(F("Initializing..."));
  #endif
}

// ======== MAIN LOOP ========
void loop() {
  float handDistance  = readDistanceCM(HAND_TRIG_PIN, HAND_ECHO_PIN);
  float levelDistance = readDistanceCM(LEVEL_TRIG_PIN, LEVEL_ECHO_PIN);

  float fillPercentValue = calcFillPercent(levelDistance);

  // Lid lock logic: once the bin is full, lock it closed. It stays locked
  // until the bin is emptied (fill drops below the full threshold).
  if (fillPercentValue >= FULL_THRESHOLD_PERCENT) {
    if (!lidLocked) {
      lidLocked = true;
      Serial.println(F("[LID] LOCKED - bin full, lid disabled until emptied"));
    }
  } else if (fillPercentValue >= 0) {
    if (lidLocked) {
      lidLocked = false;
      Serial.println(F("[LID] UNLOCKED - bin emptied, lid re-enabled"));
    }
  }

  updateLid(handDistance);          // automatic lid control
  updateAlerts(fillPercentValue);   // full-bin alert (LED + buzzer)
  updateDisplay(fillPercentValue, lidState);  // serial + optional LCD

  delay(300);   // simple loop delay keeps the serial output readable
}
