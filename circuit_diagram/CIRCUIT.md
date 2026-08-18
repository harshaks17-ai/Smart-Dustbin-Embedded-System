# Circuit Diagram & Complete Wiring Instructions

All connections below use an **Arduino UNO**. For an **ESP32**, the logic is
identical; just pick any free GPIO pins and update the `#define` pin numbers in
the code (ESP32 output pins need ~3.3 V servo signal tolerance - use a servo
that accepts 3.3 V logic or a level shifter).

---

## 1. Pin map (quick reference)

| Component | Pin on component | Arduino UNO pin |
|-----------|------------------|-----------------|
| Hand sensor VCC | VCC | 5V |
| Hand sensor GND | GND | GND |
| Hand sensor TRIG | TRIG | 9 |
| Hand sensor ECHO | ECHO | 8 |
| Level sensor VCC | VCC | 5V |
| Level sensor GND | GND | GND |
| Level sensor TRIG | TRIG | 7 |
| Level sensor ECHO | ECHO | 6 |
| Servo | VCC | 5V (external supply recommended) |
| Servo | GND | GND (common ground!) |
| Servo | Signal | 10 |
| Buzzer | positive (+) | 5 |
| Buzzer | negative (-) | GND |
| Green LED | anode (long leg) | 4 (via 220 ohm) |
| Green LED | cathode (short leg) | GND |
| Red LED | anode (long leg) | 3 (via 220 ohm) |
| Red LED | cathode (short leg) | GND |
| LCD (I2C, optional) | VCC | 5V |
| LCD (I2C, optional) | GND | GND |
| LCD (I2C, optional) | SDA | A4 |
| LCD (I2C, optional) | SCL | A5 |

---

## 2. Arduino UNO <-> Ultrasonic Sensor 1 (hand / object detection)

HC-SR04 has 4 pins: VCC, TRIG, ECHO, GND.

```
HC-SR04 (hand)        Arduino UNO
----------------     --------------
VCC (1)         --->  5V
TRIG (2)        --->  D9
ECHO (3)        --->  D8
GND (4)         --->  GND
```

- **TRIG** is an OUTPUT: the Arduino sends a 10 us HIGH pulse here.
- **ECHO** is an INPUT: it returns a HIGH pulse whose width is proportional to
  the distance to the nearest object.

## 3. Arduino UNO <-> Ultrasonic Sensor 2 (waste level)

```
HC-SR04 (level)       Arduino UNO
----------------     --------------
VCC (1)         --->  5V
TRIG (2)        --->  D7
ECHO (3)        --->  D6
GND (4)         --->  GND
```

This sensor is mounted at the top of the bin, looking down at the waste.

## 4. Servo motor

```
Servo (SG90)          Arduino UNO
-----------          --------------
VCC / red    --->  5V (use external 5V supply for more than 1 servo)
GND / brown  --->  GND (must share ground with the Arduino)
Signal / orange --> D10
```

> The lid arm is glued/attached to the servo horn. Servo at 0 deg = lid closed,
> 90 deg = lid open.

## 5. Buzzer

```
Active buzzer         Arduino UNO
-----------          --------------
positive (+)   --->  D5
negative (-)   --->  GND
```

## 6. LEDs

Use a 220 ohm resistor in series with each LED anode.

```
Green LED            Arduino UNO
---------           --------------
anode (long)  --->  resistor (220) ---> D4
cathode       --->  GND

Red LED              Arduino UNO
---------           --------------
anode (long)  --->  resistor (220) ---> D3
cathode       --->  GND
```

## 7. Optional LCD (I2C 16x2)

```
LCD I2C module        Arduino UNO
---------------      --------------
VCC            --->  5V
GND            --->  GND
SDA            --->  A4
SCL            --->  A5
```

Only 4 wires - this is why the I2C backpack version is beginner-friendly.
If the screen shows nothing, try changing the I2C address in the code from
`0x27` to `0x3F` (many displays use one of the two).

---

## 8. ASCII overview

```
                     +---------------------------+
                     |      ARDUINO UNO          |
                     |  +--+   +--+  +--+  +--+  |
        HC-SR04 #1   |  |D9|   |D8|  |D7|  |D6|  |   HC-SR04 #2
   (hand) TRIG ----->|  +--+   +--+  +--+  +--+  |<--- TRIG (level)
           ECHO <----|                           |<--- ECHO (level)
                     |  +--+ +--+ +--+ +--+ +--+ |
                     |  |D10|D5 |D4 |D3 |A4/A5  |
                     |  +--+ +--+ +--+ +--+ +--+ |
                     +---------------------------+
                        |     |    |    |     |
                       SIG   BUZ  GRL  RED  SDA/SCL
                        |     |    |    |     |
                     [Servo][Buz][G-LED][R-LED] [LCD I2C]
```

---

## 9. Common wiring mistakes

1. **HC-SR04 needs 5 V**, not 3.3 V - it will behave erratically on 3.3 V.
2. **ECHO must go to a 5 V tolerant input** (true on UNO). On ESP32 use a
   voltage divider or a 3.3 V sensor module.
3. **Servo must share ground** with the Arduino, or the signal gets corrupted.
4. **Servo power**: with more than one servo, power the servo from a separate
   5 V supply (common ground!) - the Arduino's 5 V regulator cannot supply the
   servo's stall current.
5. **LEDs without resistors** burn out. Always use 220-330 ohm.
6. **Buzzer polarity**: active buzzers have a + and -; reversing them prevents
   sound.
7. Sensor mounted so waste can block its beam but not the hand sensor's view.

> Draw the exact circuit in Wokwi/Tinkercad (see `simulation/WOKWI_GUIDE.md`)
> before touching real hardware - it catches almost every mistake above.
