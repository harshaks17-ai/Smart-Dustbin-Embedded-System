/*
 * 03_BIN_LEVEL
 * Goal: Detect the waste level inside the bin and compute fill %.
 * Wiring : Sensor TRIG -> 7, ECHO -> 6, VCC -> 5V, GND -> GND
 * Formula:
 *   Fill level   = BinHeight - MeasuredDistance
 *   Fill percent = (FillLevel / BinHeight) * 100
 * Serial Monitor: prints distance and fill percentage.
 * Change BIN_HEIGHT_CM to match YOUR bin (sensor to bin-bottom distance).
 */
#define TRIG_PIN      7
#define ECHO_PIN      6
#define BIN_HEIGHT_CM 30

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  Serial.println("Bin level test ready");
}

void loop() {
  float levelDistance = readDistanceCM(TRIG_PIN, ECHO_PIN);
  float percent       = calcFillPercent(levelDistance);

  if (levelDistance < 0) {
    Serial.println("Level sensor: invalid reading");
  } else {
    Serial.print("Distance to waste: ");
    Serial.print(levelDistance);
    Serial.print(" cm | Bin fill: ");
    Serial.print(percent);
    Serial.println(" %");
  }
  delay(500);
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
