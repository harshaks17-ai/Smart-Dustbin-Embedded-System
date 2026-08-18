/*
 * 02_SERVO_LID
 * Goal: Open the dustbin lid automatically when an object comes near.
 * Wiring : Sensor TRIG -> 9, ECHO -> 8, Servo signal -> 10
 *          Servo VCC -> 5V (external 5V supply for real robots), GND -> GND
 * Behavior:
 *   - Object within 20 cm  -> servo rotates to 90 deg (lid OPEN)
 *   - Object moves away    -> servo returns to 0 deg (lid CLOSED)
 * Serial Monitor: shows "[LID] OPEN" and "[LID] CLOSED"
 */
#include <Servo.h>

#define TRIG_PIN 9
#define ECHO_PIN 8
#define SERVO_PIN 10

#define LID_OPEN_THRESHOLD_CM 20
#define LID_OPEN_DELAY_MS   3000
#define SERVO_CLOSED_ANGLE    0
#define SERVO_OPEN_ANGLE     90

Servo lidServo;
int   lidState      = 0;               // 0 = closed, 1 = open
unsigned long lidOpenMillis = 0;

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  lidServo.attach(SERVO_PIN);
  lidServo.write(SERVO_CLOSED_ANGLE);
  Serial.println("Automatic lid test ready");
}

void loop() {
  float handDistance = readDistanceCM(TRIG_PIN, ECHO_PIN);
  updateLid(handDistance);
  delay(200);
}

void updateLid(float handDistanceCM) {
  bool objectNear = (handDistanceCM > 0) &&
                    (handDistanceCM <= LID_OPEN_THRESHOLD_CM);

  if (objectNear && lidState == 0) {
    lidServo.write(SERVO_OPEN_ANGLE);
    lidState = 1;
    lidOpenMillis = millis();
    Serial.println("[LID] OPEN");
  }

  if (lidState == 1 && !objectNear &&
      (millis() - lidOpenMillis >= LID_OPEN_DELAY_MS)) {
    lidServo.write(SERVO_CLOSED_ANGLE);
    lidState = 0;
    Serial.println("[LID] CLOSED");
  }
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
