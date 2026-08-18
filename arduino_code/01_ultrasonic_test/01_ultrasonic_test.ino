/*
 * 01_ULTRASONIC_TEST
 * Goal: Read distance from ONE HC-SR04 ultrasonic sensor and print it.
 * Wiring : TRIG -> pin 9, ECHO -> pin 8, VCC -> 5V, GND -> GND
 * Serial Monitor (9600 baud): shows "Distance: XX.XX cm"
 * Test  : Move your hand close and far; the printed distance must change.
 */
#define TRIG_PIN 9
#define ECHO_PIN 8

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  Serial.println("Ultrasonic sensor test ready");
}

void loop() {
  float distance = readDistanceCM(TRIG_PIN, ECHO_PIN);

  if (distance < 0) {
    Serial.println("Distance: out of range / invalid");
  } else {
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
  }
  delay(500);
}

float readDistanceCM(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);  // 30 ms timeout
  if (duration == 0) return -1.0f;

  float distanceCM = duration * 0.0343f / 2.0f;
  if (distanceCM < 2.0f || distanceCM > 400.0f) return -1.0f;
  return distanceCM;
}
