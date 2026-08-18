# Project Report

## Smart Dustbin - Industry-Oriented Embedded System

---

## 1. Project Explanation

### What is a Smart Dustbin?

A Smart Dustbin is a waste bin with embedded electronics that:

1. **Opens its lid automatically** when a hand/object approaches (touchless),
2. **Detects how full the bin is** using a level sensor,
3. **Alerts** (buzzer + red LED + display) when it is full,
4. Optionally reports status to a display or over Wi-Fi (IoT).

### Simple Explanation

Imagine a dustbin that opens by itself when you bring your hand near it, like
the automatic doors at a mall. Inside, a sensor measures how much garbage has
been collected. When the bin is 90% full, a red light turns on and a buzzer
beeps so someone comes to empty it - nobody has to lift the lid or open the bin
to check.

### Technical Explanation

A microcontroller (Arduino UNO) continuously:

- Fires a 10 us trigger pulse on one HC-SR04 ultrasonic sensor (TRIG) and
  measures the echo pulse width (ECHO) with `pulseIn()` to compute the
  **hand distance** via `distance = (time * 343 m/s) / 2`.
- If the hand distance is below a threshold (e.g. 20 cm), it commands a
  **servo motor** (PWM) to rotate the lid from 0 deg (closed) to 90 deg (open),
  then back after a timeout.
- A second HC-SR04 mounted above the waste measures the **distance to the
  waste surface**. Fill level = bin height - measured distance, converted to a
  fill percentage.
- When fill >= 90%, the firmware drives a buzzer (1 kHz `tone()`) and a red
  LED; otherwise a green LED shows normal status.
- Status is printed on the Serial Monitor and an optional I2C LCD.

### Problem it solves

- Overflowing bins left uncollected.
- Manual, unhygienic lid contact (bacteria / infection spread - critical in
  hospitals and during pandemics).
- Inefficient collection routes (trucks visit bins that are only 20% full).
- No data on waste generation patterns.

### Why this is useful in smart cities, hospitals, offices, malls, airports, industries, public spaces

| Location | Benefit |
|----------|---------|
| Smart cities | Optimal collection routes, less overflow, cleaner streets |
| Hospitals | Touchless disposal reduces infection risk |
| Airports / railway stations | High-traffic bins emptied before overflowing |
| Malls / offices | Better hygiene and image, less staff time checking bins |
| Education campuses | Teaches IoT/waste discipline and lowers cleaning cost |
| Industrial facilities | Monitors waste from processes, safer work environment |
| Public sanitation | Data-driven municipal planning and sustainability reporting |

### How it demonstrates embedded system concepts

It combines sensing (ultrasonic), actuation (servo), signal generation (PWM),
threshold logic, timing, feedback, and optional communication (I2C/Serial) - a
complete "sense-think-act" loop, which is the core of every embedded system.

---

## 2. Industry Relevance & Business Value

**Companies using similar systems:** Bigbelly (solar-powered smart bins with
cloud alerts), Enevo (sensor-based waste collection analytics), Waste
Management Inc. (smart containers), and many city pilots ("Urban Future Lab").

### Business value

- **Touchless operation** -> better hygiene, fewer contaminated surfaces.
- **Better hygiene** -> reduced infection spread, healthier citizens/workers.
- **Less manual monitoring** -> staff time freed for other work.
- **Improved waste collection** -> routes optimized by actual fill data, fewer
  trucks, less fuel, lower CO2.
- **Reduced overflow** -> cleaner public spaces, fewer complaints/pests.
- **Better maintenance efficiency** -> bins serviced only when needed; sensors
  reveal faults early.

The same architecture (sensor + MCU + actuator + alert + connectivity) is used
in industrial automation, smart agriculture, and smart city IoT, which is why
this is a strong interview/showcase project.

---

## 3. Tech Stack / Hardware Options

### Option A - Easy (Beginner)
- Arduino UNO
- 1x HC-SR04 ultrasonic sensor (hand detection)
- 1x Servo motor
- 1x Buzzer, 2x LED
- **Difficulty:** low | **Output:** touchless lid only
- **Hardware:** mandatory, or use Wokwi/Tinkercad simulation

### Option B - Recommended (Best for students)
- Arduino UNO or ESP32
- 2x HC-SR04 (hand + waste level)
- 1x Servo motor
- Buzzer + green/red LEDs
- Optional I2C LCD/OLED
- **Difficulty:** medium | **Output:** automatic lid + fill % + full-bin alert
- **Hardware:** can be fully simulated in Wokwi

### Option C - Advanced (IoT showcase)
- ESP32
- 2x HC-SR04 (or ultrasonic+IR)
- Servo, OLED
- Wi-Fi alert (Blynk / ThingsBoard / custom HTTP)
- Cloud dashboard, multiple bins monitored
- **Difficulty:** high | **Output:** real-time cloud dashboard, alerts anywhere
- **Hardware:** needs an ESP32 board; simulation via Wokwi (ESP32) possible

> **Recommended choice: Option B.** It shows the full sense-think-act chain,
> is fully simulatable, requires no internet, and is easy to explain in an
> interview. Option C is a natural "future work" section for the README.

---

## 4. Embedded System Concepts Used

| Concept | Where / How used in this project |
|---------|----------------------------------|
| Microcontroller | Arduino UNO (ATmega328P) runs the control loop |
| GPIO | Digital pins configure TRIG (out), ECHO (in), LEDs, buzzer |
| Ultrasonic sensor | HC-SR04: time-of-flight distance measurement |
| IR sensor (optional) | Alternative for lid triggering in bright areas |
| Servo motor | Lid actuation, controlled by PWM |
| PWM | Servo position via 50 Hz PWM pulse width (~1-2 ms) |
| Buzzer | Audio alert on full bin (1 kHz tone) |
| LED | Status indication (green = normal, red = full) |
| LCD/OLED (optional) | I2C display of fill % and lid state |
| Timer / delay | `millis()` timing for lid timeout; `delay()` between reads |
| Embedded C / Arduino | Firmware: setup/loop, functions, modular structure |
| Threshold logic | `if (distance <= 20 cm)` open lid; `if (percent >= 90)` alert |
| Sensor calibration | Set `BIN_HEIGHT_CM` and thresholds to the real bin |
| Interrupts (optional) | `pulseIn()` uses the input capture; advanced versions can use `attachInterrupt` |

---

## 5. Hardware Components

| Component | Purpose | Input/Output | Connection role | Expected behavior |
|-----------|---------|--------------|-----------------|-------------------|
| Arduino UNO / ESP32 | Brain of the system | Digital I/O, 5V/GND | Central controller | Runs firmware, reads sensors, drives outputs |
| HC-SR04 #1 (hand) | Detect approaching hand/object | TRIG out, ECHO in | Pins D9/D8 | Returns distance ~2-400 cm |
| HC-SR04 #2 (level) | Detect waste surface distance | TRIG out, ECHO in | Pins D7/D6 | Fill % derived from its reading |
| Servo (SG90) | Rotates the lid | PWM signal (50 Hz) | Pin D10 | 0 deg closed, 90 deg open |
| Buzzer | Full-bin audible alert | Voltage in | Pin D5 | Beeps at 1 kHz when bin full |
| Green LED | Normal status | Voltage in | Pin D4 (via 220R) | ON when fill < 90% |
| Red LED | Full-bin status | Voltage in | Pin D3 (via 220R) | ON when fill >= 90% |
| LCD/OLED (optional) | Show fill % and lid state | I2C (SDA/SCL) | A4/A5 | Shows "Bin: 50% / Lid: OPEN" |
| Breadboard | Mount components | - | - | Provides power rails and easy wiring |
| Jumper wires | Connect everything | - | - | Signal + power routing |
| Power supply | 5V for MCU/sensors/servo | 5V/GND | - | Stable operation; external supply for servo |

---

## 6. Project Architecture

### Text-based architecture diagram

```
                     INPUTS                  PROCESSING              OUTPUTS
                 +-------------+          +---------------+       +--------------+
                 | HC-SR04 #1  |          |               |       | Servo        |
  Hand/Object -->| (distance)  |--------->|  readDistance  |------>| (lid angle)  |
                 +-------------+          |  threshold?   |       +--------------+
                 +-------------+          |  open/close   |       +--------------+
                 | HC-SR04 #2  |          |  lid logic    |       | LED green    |
  Waste level -->| (distance)  |--------->|  fill % calc  |------>| (normal)     |
                 +-------------+          |  full check   |       +--------------+
                                          |               |       +--------------+
                                          |  (Arduino     |       | LED red      |
                                          |   firmware)   |------>| (full)       |
                                          |               |       +--------------+
                                          |               |       +--------------+
                                          |               |       | Buzzer       |
                                          |               |------>| (alert)      |
                                          |               |       +--------------+
                                          |               |       +--------------+
                                          |               |       | Serial / LCD |
                                          |               |------>| (status)     |
                                          +---------------+       +--------------+
```

### Input / Output table

| Input | Source | Processing | Output |
|-------|--------|-----------|--------|
| Hand distance | HC-SR04 #1 | Compare with LID_OPEN_THRESHOLD_CM | Servo open/close, lid status |
| Level distance | HC-SR04 #2 | Fill % = (BinHeight - d)/BinHeight*100 | Fill %, LED, buzzer, display |

### Sensor threshold table

| Threshold | Value | Purpose |
|-----------|-------|---------|
| LID_OPEN_THRESHOLD_CM | 20 cm | Open lid when object closer than 20 cm |
| FULL_THRESHOLD_PERCENT | 90% | Trigger red LED + buzzer |
| Valid range | 2 - 400 cm | HC-SR04 working range (else invalid) |

### Control flow

```
setup() -> init pins, servo closed, LCD welcome
loop()  ->
    handDistance  = readDistanceCM(hand sensor)
    levelDistance = readDistanceCM(level sensor)
    percent       = calcFillPercent(levelDistance)
    updateLid(handDistance)
    updateAlerts(percent)
    updateDisplay(percent, lidState)
    delay(300 ms)
```

---

## 7. Implementation Plan (12 Phases)

| Phase | Objective | Tasks | Expected output | Common mistakes | How to verify |
|-------|-----------|-------|-----------------|-----------------|---------------|
| 1 | Dev environment | Install Arduino IDE, drivers, Servo lib | IDE opens, board detected | Wrong port / missing drivers | Upload Blink example |
| 2 | Component selection | Choose Option B, list parts | BOM list | Buying incompatible parts | Check pin voltage levels |
| 3 | Circuit creation | Breadboard per CIRCUIT.md | Working circuit | Loose wires, reversed LEDs | Visual check + multimeter |
| 4 | Ultrasonic interfacing | Run 01_ultrasonic_test | Distance prints | ECHO on wrong pin, bad 5V | Move hand, value changes |
| 5 | Servo interfacing | Run 02_servo_lid | Lid opens/closes | Servo stalls (power) | Watch horn rotate |
| 6 | Automatic lid logic | Refine threshold + delay | Touchless lid | Lid opens too far/close | Adjust threshold constant |
| 7 | Bin-level detection | Run 03_bin_level | Fill % prints | Wrong BIN_HEIGHT_CM | Fill bin, % rises |
| 8 | LED/Buzzer alert | Run 04_alert_system | Alert on 90% | Buzzer polarity | Fill to 90%, hear beep |
| 9 | LCD/OLED (optional) | Add I2C display | Shows % and lid state | Wrong I2C address | Change 0x27<->0x3F |
| 10 | Full integration | Merge modules into SmartDustbin.ino | Whole system works | Module wiring conflicts | Full test script (docs/TESTING.md) |
| 11 | Testing & calibration | Run all test cases | Pass report | Untested edge cases | docs/TESTING.md checklist |
| 12 | GitHub upload | Follow docs/GITHUB_UPLOAD.md | Public repo with README | Committing build files | Review repo on GitHub |

---

## 8. Bin-Level Calculation (worked examples)

`Fill percent = (BIN_HEIGHT_CM - measured distance) / BIN_HEIGHT_CM * 100`
with `BIN_HEIGHT_CM = 30`.

| State | Measured distance | Fill level | Fill % |
|-------|-------------------|------------|--------|
| Empty | 30.0 cm | 0 cm | 0% |
| 25% full | 22.5 cm | 7.5 cm | 25% |
| 50% full | 15.0 cm | 15 cm | 50% |
| 75% full | 7.5 cm | 22.5 cm | 75% |
| 90% full | 3.0 cm | 27 cm | 90% |
| Full | ~2.0 cm | ~28 cm | ~93% |

**Choosing thresholds:** measure the real distance from the sensor to the bin
bottom and set `BIN_HEIGHT_CM`. Set `FULL_THRESHOLD_PERCENT` between 80 and 95
- lower for high-traffic areas (empty earlier), higher for remote bins. Add a
small dead zone (min 2 cm) so a completely full bin does not report 100%+
(physics limit of the sensor).
