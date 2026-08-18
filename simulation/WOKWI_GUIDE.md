# Virtual Simulation - Wokwi Guide

No hardware? No problem. Run the **entire** project in a browser with Wokwi and
capture screenshots as proof of work.

> **Why Wokwi?** It is free, runs real Arduino sketches, and simulates the
> HC-SR04 ultrasonic sensor, servo motor, buzzer, LEDs, and I2C LCD
> faithfully. Tinkercad Circuits is a valid alternative (see section 6).

---

## 1. How to load this project in Wokwi (online editor)

1. Open https://wokwi.com and sign in (free account).
2. Click **New Project** -> select **Arduino Uno**.
3. In the editor, click **Diagram.json** (left panel) and replace its content
   with the contents of `simulation/wokwi/diagram.json`.
4. Click **Code** (left panel), select `sketch.ino`, and paste the full code
   from `src/SmartDustbin/SmartDustbin.ino`.
5. Click the green **Play** button.

> **IMPORTANT - add the LCD library.** Wokwi does NOT load libraries from
> `diagram.json`. The sketch uses `LiquidCrystal I2C`, which is not built-in.
> Do ONE of these:
>   - In Wokwi, click the **Library Manager** tab (the `+` in the code editor),
>     search `LiquidCrystal I2C`, and add it; **or**
>   - create a file named `libraries.txt` in the project (same place as
>     `sketch.ino`) with this single line: `LiquidCrystal I2C`
>     (a copy is provided at `simulation/wokwi/libraries.txt`).
> If you skip the LCD entirely, just comment out the `#define USE_LCD` line
> in the sketch - then no extra library is needed.

> **Alternative (Wokwi CLI / offline):** install the Wokwi VS Code extension,
> open this repo folder, and press F1 -> "Wokwi: Start Simulator". The
> `simulation/wokwi/diagram.json` file is used automatically (move it to the
> repo root as `diagram.json` if needed).

---

## 2. Step-by-step test script (what to do in the simulator)

| Step | Action | Expected result |
|------|--------|-----------------|
| 1 | Project created, diagram pasted, code pasted | Simulation starts |
| 2 | Click on the hand-detection ultrasonic sensor (`us-hand`) | Property panel opens |
| 3 | Change its `distance` from `25` to `5` cm | Lid servo rotates to 90°; serial prints `[LID] OPEN` |
| 4 | Change `us-hand` distance back to `25` cm | After ~3 s the lid closes; serial prints `[LID] CLOSED` |
| 5 | Click the level sensor (`us-level`), set `distance` to `22` | Bin fill shows ~25% |
| 6 | Set `us-level` distance to `15` | Bin fill shows ~50% |
| 7 | Set `us-level` distance to `7.5` | Bin fill shows ~75% |
| 8 | Set `us-level` distance to `3` | Bin fill shows 90% -> red LED ON + buzzer beeps + `[ALERT] BIN FULL` |
| 9 | Set `us-level` distance back to `20` | Alert clears, green LED ON again |

The LCD (if enabled) shows `Bin: 50%` and `Lid: OPEN/CLOSED` on its two rows.

---

## 3. What the Serial Monitor should show

```
=== SMART DUSTBIN READY ===
Bin fill: 50 | Lid: CLOSED
Bin fill: 50 | Lid: CLOSED
[LID] OPEN
Bin fill: 50 | Lid: OPEN
Bin fill: 50 | Lid: OPEN
[LID] CLOSED
Bin fill: 50 | Lid: CLOSED
...
[ALERT] BIN FULL - please empty the dustbin!
Bin fill: 90 | Lid: CLOSED
...
```

---

## 4. Why fill % changes when you set the level sensor to 22 / 15 / 7.5 / 3

`BIN_HEIGHT_CM = 30`. Fill % = `(30 - distance) / 30 * 100`:

| Level sensor distance | Fill level (30 - d) | Fill % |
|-----------------------|--------------------|--------|
| 30 cm | 0 cm | 0% (empty) |
| 22.5 cm | 7.5 cm | 25% |
| 15 cm | 15 cm | 50% |
| 7.5 cm | 22.5 cm | 75% |
| 3 cm | 27 cm | 90% (alert!) |
| ~2 cm | ~28 cm | ~93% (full) |

---

## 5. Screenshots you should capture in Wokwi

Save each as `screenshots/...` (see `docs/GITHUB_UPLOAD.md`):

1. Complete circuit in the editor (parts + wiring)
2. Lid **closed** state (hand sensor distance = 25)
3. Object detected, lid **open** (hand sensor distance = 5)
4. Serial Monitor showing `[LID] OPEN`
5. Level sensor at `15` -> **50%** on LCD/Serial
6. Level sensor at `3` -> **90%** -> red LED + alert in Serial Monitor
7. LCD showing `Bin: 90%` / `Lid: OPEN` (if LCD used)

---

## 6. Alternative: Tinkercad Circuits

Tinkercad has an ultrasonic distance sensor, servo, buzzer, and LEDs.

1. Sign in at https://www.tinkercad.com -> Circuits -> **New Circuit**.
2. Drag: Arduino Uno R3, Ultrasonic Distance Sensor x2, Servo, Buzzer,
   LED x2 (green, red), resistors (220 ohm).
3. Wire exactly as in `circuit_diagram/CIRCUIT.md`.
4. Code -> select "Blocks + Text" -> paste the sketch (delete the
   `#define USE_LCD` block if Tinkercad complains; Tinkercad has no I2C LCD).
5. Click **Start Simulation**. Move the sensor target sliders to change
   distances and verify lid + alert behavior.

> Limitation: Tinkercad cannot change the ultrasonic distance live as smoothly
> as Wokwi and has no I2C LCD. Use Wokwi for the "wow" screenshots.

---

## 7. Simulation proof to upload to GitHub

- `simulation/wokwi/diagram.json` (the exact circuit definition)
- The full sketch in `src/SmartDustbin/`
- Screenshots of the running simulation (folder `screenshots/`)
- A short clip (optional) showing the lid opening and the full-bin alert
- Serial Monitor export / log saved to `outputs/serial_log.txt`

This proves the project works even without physical hardware, which is exactly
what recruiters and examiners want to see.
