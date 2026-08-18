# arduino_code/ - Incremental Learning Sketches

Each folder is a self-contained Arduino sketch (open the folder in Arduino IDE and press Upload).

| Step | Sketch                | What it teaches                                        |
|------|-----------------------|--------------------------------------------------------|
| 01   | `01_ultrasonic_test`  | Reading distance from one HC-SR04 ultrasonic sensor    |
| 02   | `02_servo_lid`        | Automatic lid open/close using the sensor + servo     |
| 03   | `03_bin_level`        | Waste-level detection and fill-percentage calculation  |
| 04   | `04_alert_system`     | Buzzer + red/green LED full-bin alert logic            |
| 05   | (full project)        | Use `../src/SmartDustbin/SmartDustbin.ino` - the complete integrated system |

## Upload instructions
1. Open Arduino IDE -> File -> Open -> select the `.ino` file inside the step folder.
2. Tools -> Board -> Arduino UNO.
3. Tools -> Port -> select the COM port of your board.
4. Click the right-arrow Upload button.
5. Tools -> Serial Monitor -> set baud rate to `9600`.

## Suggestion
Build the project one step at a time (01 -> 04). This is exactly the
"Phase" plan in `docs/PROJECT_REPORT.md` and makes every day a
proof-of-work commit on GitHub.
