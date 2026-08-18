# 05 - Full integrated system

The complete integrated Smart Dustbin sketch (both sensors, servo, LEDs,
buzzer, optional LCD, serial output) lives in:

```
src/SmartDustbin/SmartDustbin.ino
```

It is the merge of steps 01-04 plus the optional LCD module. Open it directly
in Arduino IDE, or paste it into the Wokwi simulator together with
`simulation/wokwi/diagram.json`.

Why it lives in `src/`: it is the canonical, single source of truth for the
final firmware, while `arduino_code/` keeps the incremental learning steps.
