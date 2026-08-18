/*
 * 04_ALERT_SYSTEM
 * Goal: Raise a full-bin alert using a buzzer and LEDs.
 * Wiring :
 *   Level sensor TRIG -> 7, ECHO -> 6
 *   Buzzer positive -> 5 (active buzzer), negative -> GND
 *   Green LED anode -> 4 (via 220 ohm), cathode -> GND
 *   Red LED anode   -> 3 (via 220 ohm), cathode -> GND
 * Behavior:
 *   fill >= 90%  -> red LED ON, buzzer beeps (tone 1 kHz)
 *   fill <  90%  -> green LED ON, no sound
 */
#define LEVEL_TRIG_PIN 7
#define LEVEL_ECHO_PIN 6
#define BUZZER_PIN     5
#define GREEN_LED_PIN  4
#define RED_LED_PIN    3

#define BIN_HEIGHT_CM          30
#define FULL_THRESHOLD_PERCENT 90

bool alertActive = false;

void setup() {
  Serial.begin(9600);
  pinMode(LEVEL_TRIG_PIN, OUTPUT);
  pinMode(LEVEL_ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  Serial.println("Alert system test ready");
}

void loop() {
  float levelDistance = readDistanceCM(LEVEL_TRIG_PIN, LEVEL_ECHO_PIN);
  float percent       = calcFillPercent(levelDistance);
  updateAlerts(percent);
  delay(300);
}

void updateAlerts(float percent) {
  if (percent >= FULL_THRESHOLD_PERCENT) {
    digitalWrite(RED_LED_PIN, HIGH);
    digitalWrite(GREEN_LED_PIN, LOW);
    if (!alertActive) {
      alertActive = true;
      tone(BUZZER_PIN, 1000);
      Serial.println("[ALERT] BIN FULL - please empty the dustbin!");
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

float calcFillPercent(float levelDistanceCM) {
  if (levelDistanceCM < 0) return -1.0f;

  float fillLevelCM = BIN_HEIGHT_CM - levelDistanceCM;
  if (fillLevelCM < 0) fillLevelCM = 0;
  float percent = (fillLevelCM / BIN_HEIGHT_CM) * 100.0f;
  if (percent > 100.0f) percent = 100.0f;
  return percent;
}

float readDistanceCM(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);
  if (duration == 0) return -1.0f;

  float distanceCM = duration * 0.0343f / 2.0f;
  if (distanceCM < 2.0f || distanceCM > 400.0f) return -1.0f;
  return distanceCM;
}
