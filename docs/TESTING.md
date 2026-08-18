# Testing Strategy

Test the system with real hardware or in the Wokwi/Tinkercad simulation. Mark
each case PASS/FAIL and record the Serial Monitor output in `outputs/`.

Simulation hint: the hand sensor is `us-hand`, the level sensor is `us-level`;
change their `distance` property to set the simulated reading.

---

## Test cases

| # | Test | Input condition | Expected output | Pass / Fail criteria |
|---|------|-----------------|-----------------|----------------------|
| 1 | No object near bin | Hand distance 40 cm (no object) | Lid stays CLOSED, green LED ON | PASS if no `[LID]` message and servo at 0 deg |
| 2 | Hand approaches bin | Hand distance <= 20 cm (e.g. 5 cm) | Lid opens: servo to 90 deg, `[LID] OPEN` | PASS if `[LID] OPEN` printed once, servo rotates |
| 3 | Lid opens | As test 2 | Lid remains open while hand is near | PASS if lid holds 90 deg |
| 4 | Lid closes after delay | Hand moves away (distance 40 cm) | After ~3 s: `[LID] CLOSED`, servo to 0 deg | PASS if closure happens ~3 s after hand removed |
| 5 | Empty bin | Level distance 30 cm | Fill 0% | PASS if serial shows `Bin fill: 0` |
| 6 | Half-full bin | Level distance 15 cm | Fill 50% | PASS if serial shows `Bin fill: 50` |
| 7 | 75% full bin | Level distance 7.5 cm | Fill 75% | PASS if serial shows `Bin fill: 75` |
| 8 | 90% full bin | Level distance 3 cm | Fill 90% | PASS if serial shows `Bin fill: 90` |
| 9 | Full bin | Level distance 2 cm | Fill ~93% | PASS if % clamps at/below 100 |
| 10 | Red LED activation | Level distance <= 3 cm | Red LED ON, green LED OFF | PASS if red lights, green off |
| 11 | Buzzer activation | Level distance <= 3 cm | 1 kHz beep, `[ALERT] BIN FULL` once | PASS if beep sounds and message prints once |
| 12 | Alert clears | Level back to 15 cm | Red LED off, green on, buzzer silent | PASS if `[ALERT]` not repeated, no beep |
| 13 | Sensor invalid reading | Sensor blocked/unplugged (duration = 0) | Returns -1, code does not crash | PASS if program keeps running, displays `--` |
| 14 | Servo not responding | Servo signal disconnected / bad power | Code still runs, alert still works | PASS if no hang, logs continue; note servo issue in report |
| 15 | Rapid repeated hand detection | Wave hand quickly in front of sensor | Lid opens once, closes once (no flicker) | PASS if exactly one OPEN + one CLOSED |

---

## Additional checks

- **Serial output format:** `Bin fill: 50 | Lid: CLOSED` every ~300 ms.
- **LCD (optional):** row 1 shows `Bin: 50%`, row 2 shows `Lid: CLOSED`.
- **Startup:** on power-up, `=== SMART DUSTBIN READY ===` is printed and the
  lid is closed.
- **Long run (30 min):** no reset, no garbled serial, alert stable.

---

## Sample expected Serial Monitor transcript

```
=== SMART DUSTBIN READY ===
Bin fill: 0 | Lid: CLOSED
[LID] OPEN
Bin fill: 50 | Lid: OPEN
Bin fill: 50 | Lid: OPEN
[LID] CLOSED
Bin fill: 90 | Lid: CLOSED
[ALERT] BIN FULL - please empty the dustbin!
Bin fill: 90 | Lid: CLOSED
```

## Filling the test report

Record results in a table like this in `reports/test_results.md`:

```
| # | Test | Hardware result | Simulation result | Notes |
|---|------|-----------------|-------------------|-------|
| 1 | No object | PASS | PASS | - |
| 2 | Hand approaches | PASS | PASS | lid opened in ~300 ms |
...
```

Screenshot each interesting state (lid open, 90% alert) into `screenshots/`.
