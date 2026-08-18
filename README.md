# Smart Dustbin - Embedded Systems Project

![Smart Dustbin](screenshots/wokwi_full_circuit.png)

> Embedded systems-based smart dustbin with **automatic lid control**,
> **waste-level monitoring**, and **full-bin alerts** using ultrasonic sensors
> and Arduino/ESP32.

| Badge | Value |
|-------|-------|
| Platform | Arduino UNO / ESP32 |
| Sensors | HC-SR04 Ultrasonic (x2) |
| Actuator | SG90 Servo Motor |
| Language | Arduino (Embedded C/C++) |
| Simulation | Wokwi (also Tinkercad) |

---

## Table of contents

1. [Overview](#overview)
2. [Problem statement](#problem-statement)
3. [Industry relevance](#industry-relevance)
4. [Features](#features)
5. [Components used](#components-used)
6. [Embedded concepts used](#embedded-concepts-used)
7. [Architecture](#architecture)
8. [Circuit connections](#circuit-connections)
9. [Folder structure](#folder-structure)
10. [Installation](#installation)
11. [Simulation steps](#simulation-steps)
12. [How to run](#how-to-run)
13. [Bin-level formula](#bin-level-formula)
14. [Screenshots](#screenshots)
15. [Test results](#test-results)
16. [Future improvements](#future-improvements)
17. [Learning outcomes](#learning-outcomes)
18. [Author](#author)

---

## Overview

The Smart Dustbin solves two everyday waste-management problems:

1. **Hygiene** - bins are opened automatically (touchless) when a hand comes
   near, using an ultrasonic sensor and a servo motor.
2. **Efficiency** - a second ultrasonic sensor measures how full the bin is.
   At 90% fill, a buzzer + red LED alert that the bin must be emptied.

The system runs on an Arduino UNO, is fully modular (one function per job),
and can be built on a breadboard or simulated 100% in Wokwi.

---

## Problem statement

- Overflowing bins go unnoticed until they smell or spill.
- Manual lid contact spreads germs (hospitals, pandemics).
- Cleaning staff waste time checking partly-empty bins.
- No data exists about how fast bins fill in different areas.

---

## Industry relevance

Similar smart-waste technology is used by **Bigbelly**, **Enevo**, and
**Waste Management Inc.** to optimize collection routes, reduce fuel cost, and
improve hygiene. This project demonstrates the same sensor + microcontroller +
actuator + alert architecture used in industrial automation and IoT smart
cities. See `docs/PROJECT_REPORT.md` for the full analysis.

---

## Features

- Touchless automatic lid opening/closing (3 s auto-close)
- Real-time waste-level monitoring (2nd ultrasonic sensor)
- Fill-percentage calculation and 90% full-bin alert
- Red LED + buzzer alert on full bin; green LED for normal status
- Optional I2C LCD showing `Bin: 50%` / `Lid: OPEN`
- Serial Monitor output for debugging and logging
- Runs on real hardware OR fully in Wokwi/Tinkercad simulation

---

## Components used

| Component | Qty | Purpose |
|-----------|-----|---------|
| Arduino UNO | 1 | Microcontroller (brain) |
| HC-SR04 ultrasonic sensor | 2 | Hand detection + waste level |
| SG90 servo motor | 1 | Lid actuation |
| Active buzzer | 1 | Full-bin audible alert |
| Green LED + 220R | 1 | Normal status |
| Red LED + 220R | 1 | Full-bin status |
| LCD 1602 I2C (optional) | 1 | Live display |
| Breadboard + jumper wires | - | Wiring |
| 5V power supply | 1 | Power |

---

## Embedded concepts used

Microcontroller, GPIO, ultrasonic time-of-flight sensing, PWM (servo),
threshold logic, sensor calibration, timer/`millis()` non-blocking timing,
error handling for invalid readings, optional I2C communication, modular
Embedded C. See `docs/PROJECT_REPORT.md` section 4.

---

## Architecture

```
Hand/Object distance --\                     /--> Servo (lid angle)
                         HC-SR04 x2 ------>  Arduino   --> Green/Red LEDs
Waste level distance ---/                     \--> Buzzer + Serial/LCD
```

### Inputs -> Processing -> Outputs

| Input | Processing | Output |
|-------|-----------|--------|
| Hand distance (HC-SR04 #1) | distance <= 20 cm? | Servo open/close, lid status |
| Level distance (HC-SR04 #2) | fill % = (BinHeight-d)/BinHeight*100 | Fill %, LEDs, buzzer, display |

---

## Circuit connections

| Component | Pins | Arduino |
|-----------|------|---------|
| Hand sensor | TRIG / ECHO | D9 / D8 |
| Level sensor | TRIG / ECHO | D7 / D6 |
| Servo | Signal | D10 |
| Buzzer | +/- | D5 / GND |
| Green LED | anode / cathode | D4 / GND (220R) |
| Red LED | anode / cathode | D3 / GND (220R) |
| LCD I2C (optional) | SDA / SCL / VCC / GND | A4 / A5 / 5V / GND |

Full wiring details: [`circuit_diagram/CIRCUIT.md`](circuit_diagram/CIRCUIT.md)

---

## Folder structure

```
Smart-Dustbin-Embedded-System/
├── src/SmartDustbin/       Final integrated Arduino sketch
├── arduino_code/           Incremental learning sketches (01-04)
├── simulation/wokwi/       Wokwi diagram.json + simulation guide
├── circuit_diagram/        Wiring instructions
├── data/                   Sample sensor data (CSV)
├── outputs/                Serial logs / exported results
├── screenshots/            Proof screenshots
├── reports/                Test reports
├── docs/                   Report, testing, interview prep, GitHub plan
├── README.md
└── .gitignore
```

---

## Installation

1. Install [Arduino IDE](https://www.arduino.cc/en/software).
2. Open `src/SmartDustbin/SmartDustbin.ino`.
3. If you use the optional LCD: install the **LiquidCrystal I2C** library
   (Library Manager) and uncomment `#define USE_LCD`.
4. Select **Tools > Board > Arduino UNO**.
5. Select **Tools > Port > COMx**.
6. Click **Upload**.
7. Open **Tools > Serial Monitor** at **9600 baud**.

---

## Simulation steps

Simulate the entire project without hardware using Wokwi (free):

1. Open [wokwi.com](https://wokwi.com) -> New Project -> Arduino Uno.
2. Replace `diagram.json` with `simulation/wokwi/diagram.json`.
3. Replace `sketch.ino` with `src/SmartDustbin/SmartDustbin.ino`.
4. Click **Play**.
5. Click the hand sensor -> set `distance` to `5` -> lid opens.
6. Click the level sensor -> set `distance` to `3` -> 90% -> red LED + buzzer.

Full step-by-step guide: [`simulation/WOKWI_GUIDE.md`](simulation/WOKWI_GUIDE.md)

---

## How to run

### Real hardware

- Wire per `circuit_diagram/CIRCUIT.md`, upload, open Serial Monitor (9600).
- Move your hand within 20 cm of sensor #1 -> lid opens.
- Fill the bin -> fill % rises; at 90% red LED + buzzer.

### Virtual simulation

- See [Simulation steps](#simulation-steps).

### Expected Serial Monitor output

```
=== SMART DUSTBIN READY ===
Bin fill: 50 | Lid: CLOSED
[LID] OPEN
Bin fill: 50 | Lid: OPEN
[LID] CLOSED
[ALERT] BIN FULL - please empty the dustbin!
Bin fill: 90 | Lid: CLOSED
```

---

## Bin-level formula

```
Fill level   = BinHeight - MeasuredDistance
Fill percent = (FillLevel / BinHeight) * 100
```

With `BIN_HEIGHT_CM = 30`:

| Measured distance | Fill % | Status |
|-------------------|--------|--------|
| 30 cm | 0% | Empty |
| 22.5 cm | 25% | Low |
| 15 cm | 50% | Half |
| 7.5 cm | 75% | High |
| 3 cm | 90% | ALERT (LED + buzzer) |

Calibrate `BIN_HEIGHT_CM` to your bin before use.

---

## Screenshots

> Replace the placeholders below after capturing your own proof. Keep them in
> `screenshots/`.

| Proof | Image |
|-------|-------|
| Full circuit (Wokwi) | `screenshots/wokwi_full_circuit.png` |
| Lid open | `screenshots/wokwi_lid_open.png` |
| Full-bin alert | `screenshots/wokwi_bin_full_alert.png` |
| Serial output | `screenshots/serial_monitor.png` |

---

## Test results

All 15 test cases (hand detection, lid open/close, fill levels, LED/buzzer
alerts, invalid readings, rapid detection) are defined in
[`docs/TESTING.md`](docs/TESTING.md). Result table: [`reports/test_results.md`](reports/test_results.md).

---

## Future improvements

- ESP32 + Wi-Fi cloud dashboard (Blynk/ThingsBoard/MQTT)
- GPS + route optimization for collection trucks
- Solar/battery power for outdoor bins
- Waste-type classification (camera/ML)
- Multi-bin monitoring network

---

## Learning outcomes

- Sensor interfacing (ultrasonic time-of-flight)
- Servo control with PWM
- Threshold logic and calibration
- Modular Embedded C firmware
- Error handling and non-blocking timing
- Simulating embedded systems before building hardware
- Professional GitHub documentation and proof-of-work portfolio building

---

## Author

**Harsha K S**

- Course: B.E. / B.Tech - Embedded Systems / Electronics
- GitHub: [@harshaks17-ai](https://github.com/harshaks17-ai/Smart-Dustbin-Embedded-System.git)
- LinkedIn: [Your Profile](https://linkedin.com/in/your-profile)

Project submitted as part of the Embedded Systems course.

---
