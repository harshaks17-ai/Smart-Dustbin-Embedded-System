# Interview Preparation

10 predicted questions with strong, structured answers. Use the STAR method
(Situation, Task, Action, Result) for any behavioural follow-ups.

---

## Q1. "Explain your project."

**Answer:**
I built a **Smart Dustbin** - an embedded system that automates waste
collection. It uses an Arduino UNO with **two ultrasonic sensors (HC-SR04)**,
a **servo motor**, a **buzzer**, and two LEDs.

The first ultrasonic sensor is mounted at the front and detects when a hand or
object comes within 20 cm. The firmware then drives a **servo motor** to open
the lid automatically - so it is completely **touchless**. Once the hand moves
away, the lid closes after about 3 seconds.

The second ultrasonic sensor is mounted inside the top of the bin, pointing
down at the waste. It measures the distance to the waste surface, and the code
computes the **fill percentage** using the formula
`(BinHeight - distance) / BinHeight * 100`. When the bin reaches **90% full**,
the red LED turns on and a buzzer beeps so cleaning staff know it needs
emptying. A green LED shows normal status, and an optional I2C LCD displays
the live fill level and lid state.

The firmware is modular - separate functions for sensor reading, lid control,
alert logic, and display - and I verified the whole system both in Wokwi
simulation and on a breadboard. This is the same architecture used by
companies like Bigbelly and Enevo for smart-city waste management.

---

## Q2. How does the HC-SR04 ultrasonic sensor measure distance?

**Answer:** The HC-SR04 works on the time-of-flight principle. The
microcontroller sends a 10-microsecond HIGH pulse on the TRIG pin. The module
emits an ultrasonic burst (40 kHz) and when it bounces back, the ECHO pin goes
HIGH for a duration proportional to the distance. Since sound travels at about
343 m/s, distance = `(echoDuration * 0.0343) / 2`. The division by 2 accounts
for the round trip. I use `pulseIn()` with a timeout to measure the ECHO pulse,
and I treat out-of-range readings (beyond ~4 m or no echo) as invalid (-1).

---

## Q3. Why did you use two ultrasonic sensors?

**Answer:** They serve two different jobs. Sensor 1 detects the **hand/object**
in front of the bin to trigger the lid - its measurement axis is horizontal.
Sensor 2 monitors the **waste level** inside the bin - its axis points down.
One sensor cannot do both because the hand sensor faces the user while the
level sensor must look at the waste surface, and they have different
thresholds (distance vs fill percentage).

---

## Q4. How do you calculate the fill percentage?

**Answer:** I define `BIN_HEIGHT_CM` as the distance from the level sensor to
the bottom of an empty bin (I calibrate it to the real bin, e.g. 30 cm). The
level sensor measures the remaining empty height. So:
`fillLevel = BIN_HEIGHT_CM - measuredDistance`, and
`percent = (fillLevel / BIN_HEIGHT_CM) * 100`.
For example, 15 cm measured with a 30 cm bin gives 50%. I clamp the result to
0-100 and use a minimum-distance dead zone (~2 cm) because the sensor cannot
measure closer than 2 cm reliably.

---

## Q5. How do you control the servo motor, and what is PWM?

**Answer:** A servo position is set by a **PWM (Pulse Width Modulation)** signal
at 50 Hz. The width of the pulse - roughly 1 ms to 2 ms - maps to the angle,
e.g. 0 to 180 degrees. The Arduino `Servo` library generates these pulses for
me; I call `lidServo.write(0)` to close the lid and `write(90)` to open it.
PWM is also a general concept - dimming LEDs, controlling DC motor speed - so
it demonstrates my understanding of embedded control signals.

---

## Q6. Why did you use delay/millis-based timing? What are the trade-offs?

**Answer:** I use `millis()` (non-blocking timestamps) for the lid's 3-second
auto-close so the loop can keep reading sensors during the wait. For a simple
project I also use a short `delay(300)` between loop iterations to keep serial
output readable. `delay()` blocks the CPU, which is fine for a simple polled
loop, but blocking delays are bad in real-time systems - that is why the lid
timer uses `millis()` instead of `delay(3000)`. In industry, one would use
timers/RTOS tasks or interrupts for more precise scheduling.

---

## Q7. What happens if the sensor gives an invalid reading?

**Answer:** My `readDistanceCM()` function returns -1 when there is no echo
(`pulseIn` times out) or the distance is outside the 2-400 cm valid range.
Callers handle it: the lid logic requires `distance > 0` before comparing to
the threshold, so an invalid reading never opens the lid accidentally, and the
display shows `--`. The program never crashes or misbehaves - this is basic
**error handling**, which is important in embedded systems.

---

## Q8. How would you make this a real IoT product?

**Answer:** Replace the Arduino UNO with an **ESP32** and add Wi-Fi. Each bin
would publish its fill percentage and location to a cloud dashboard
(Blynk/ThingsBoard/MQTT + broker). The backend could generate collection
routes for drivers based on which bins are actually full, which is exactly how
smart-city companies like Enevo optimize waste collection. I would also add
battery/solar power, SIM-based connectivity for outdoor bins, and a timestamped
data log to analyze waste patterns.

---

## Q9. What is the difference between threshold logic and calibration in this project?

**Answer:** Threshold logic is the decision rule - "if distance <= 20 cm, open
the lid" or "if fill >= 90%, alert". Calibration is the process of making that
rule correct for a specific physical setup - measuring the real `BIN_HEIGHT_CM`,
checking the sensor's minimum distance, and picking the right thresholds so a
full bin is detected accurately. Poor calibration (e.g. wrong bin height) gives
wrong percentages even with perfectly working thresholds.

---

## Q10. What did you learn, and what would you improve?

**Answer:** I learned the complete embedded development cycle - sensor
interfacing, PWM/servo control, timing, threshold logic, error handling, and
modular firmware - plus simulating before building hardware, which saved time.
Improvements: (1) ESP32 + cloud dashboard for remote monitoring, (2) ML-based
waste classification with a camera, (3) solar power for outdoor bins, (4)
battery-level monitoring, (5) multiple bins reporting to a single coordinator
for real route optimization.

---

## Quick-talk tips

- Always start with the **problem** (overflow, hygiene, inefficiency), then
  your **solution**, then the **result** (proof: simulation + test log).
- Mention industry names (Bigbelly, Enevo) to show you researched it.
- Be ready to sketch the architecture diagram from memory.
- Know your pin map and the fill-percentage formula cold.
