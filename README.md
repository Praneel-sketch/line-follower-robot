# Connected Line Follower Robot

Basic Multidisciplinary Project, VIT Chennai, 2026 (graded S).

An ESP32 robot car with three modes, switched from an Android app over Bluetooth:

- **Line follow:** two IR sensors keep it on the line; it stops if it loses the line.
- **Edge detection:** it drives forward until a sensor sees the edge of the table, then backs off, turns and stops.
- **Manual:** forward, back, left, right and stop from the app.

## Hardware

ESP32 development board, 2 IR sensors, L298N motor driver, 2 DC gear motors on a two-wheel-drive chassis, battery.

## Software

- `line_follower_robot.ino`: the ESP32 firmware (Arduino framework, `BluetoothSerial`; the robot shows up as `ESP32_Robot`).
- The phone app was built in MIT App Inventor. It sends one-character commands: `1` line follow, `2` edge detection, and `f` `b` `l` `r` `s` for manual driving.
