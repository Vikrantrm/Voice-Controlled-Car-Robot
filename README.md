# Voice-Controlled Robot Car

We built a four-wheel car that responds to spoken directions from an Android phone. An Arduino Uno receives each command over Bluetooth and controls the motors. This was our second-year Diploma ECE team project at K. L. Nagaswamy Memorial Polytechnic College, Madurai.

[**Watch the demo with sound (31 s, MP4)**](Voice-Demo.mp4) · [Arduino sketch](Voice-Controlled-Car-Robot.ino) · [Build photos](Build-Photos.pdf) · [Project report](Project-Report.pdf)

| Our prototype | Right and left turns |
| :---: | :---: |
| [<img src="Prototype.jpg" width="560" alt="Four-wheel robot with a battery pack, motor shield and HC-05 on a black chassis">](Build-Photos.pdf) | [<img src="Drive-Test.gif" width="286" alt="The car turns right and then left on a tiled floor">](Voice-Demo.mp4) |

**Drive test · 19 January 2025** — The car moves forward, reverses and turns in both directions. The recording captures all four spoken commands. The sketch also accepts “stop”.

## Problem statement

Holding a joystick or keeping a finger on a touchscreen can be difficult for someone with limited hand movement. We wanted to see whether a short spoken phrase could replace that continuous input on a model car.

## Proposed solution

We used the phone for speech recognition and the Arduino for motor control. The phone sends a short text message for each phrase. The Arduino runs the motors for a set time, then releases them automatically.

## System workflow

![The Android app sends text to the HC-05. An Arduino Uno reads it at 9600 baud and controls four motors through a shield.](Voice-Control.svg)

1. The **Android app** recognises a phrase such as “turn left” and sends `*turn left#`.
2. The **HC-05 Bluetooth module** passes this text to the Uno over its serial port.
3. The **Arduino Uno** matches the text to a routine that sets the direction of each motor. The **HW-130 shield** supplies power to the motors.

## Voice commands

The table shows the delays in the [published sketch](Voice-Controlled-Car-Robot.ino). The car runs longer on the straight sections of the recorded test.

| Say | App sends | Sketch action |
| --- | --- | --- |
| Move forward | `*move forward#` | Drive for 0.5 s |
| Move backward | `*move backward#` | Reverse for 0.5 s |
| Turn right | `*turn right#` | Turn for 1.5 s |
| Turn left | `*turn left#` | Turn for 1.5 s |
| Stop | `*stop#` | Release all four motors |

**Stop timing** — The sketch finishes its current delay before reading another command. A stop request cannot interrupt a timed move, and the wheels can coast after release.

## Key components

| Subsystem | Hardware or software |
| --- | --- |
| Voice input | Android phone with a speech recognition app |
| Wireless link | HC-05 Bluetooth module, UART at 9600 baud |
| Controller | Arduino Uno (ATmega328P), programmed in the Arduino IDE |
| Motor control | HW-130 shield, four channels (M1–M4), `AFMotor.h` |
| Drive system | Four 100 RPM DC gear motors and four wheels |
| Power | Battery pack and on/off switch |

The [original report](Project-Report.pdf) mentions both L293D and L298N drivers. The [close-up on page 2](Build-Photos.pdf) shows the HW-130 shield fitted to our car. The sketch uses the [Adafruit Motor Shield V1 library](https://github.com/adafruit/Adafruit-Motor-Shield-library).

## Trying the sketch

1. Open [Voice-Controlled-Car-Robot.ino](Voice-Controlled-Car-Robot.ino) in a folder named `Voice-Controlled-Car-Robot`. Install the V1 library linked above.
2. Keep the wheels off the ground. Disconnect the HC-05 from the Uno’s serial pins for the USB test. Select **Arduino Uno** and the correct port, then upload.
3. Set Serial Monitor to **9600 baud** and **No line ending**. Send `*move forward#` once and check the wheel directions.
4. For voice control, reconnect the HC-05 and pair it with an Android phone. Use an app that sends the exact strings in the table. The Android app source is not included.

The sketch preserves the [original command mapping](https://github.com/Vikrantrm/Voice-Controlled-Car-Robot/blob/main/Code.txt). For example, `*move forward#` calls `right()`, which drives M1 and M2 in the opposite direction to M3 and M4. Wheel direction depends on motor wiring. See the [full motor table](Build-Photos.pdf) before adapting the sketch to another chassis.

## Applications and future work

A small service robot could use this interface to carry items across a room. Our next priority would be to let a stop request interrupt movement. A camera and gas sensor could also help an operator inspect a space remotely.

## Team members

- Sudharshanan S
- [Vikrant R M](https://github.com/Vikrantrm)
- Niranjan Balaji V A

**Project guide** — Mrs. R. M. Shanthi, Assistant Head of Department, ECE<br>
**Programme** — Diploma in Electronics and Communication Engineering, second year<br>
**College** — K. L. Nagaswamy Memorial Polytechnic College, Madurai<br>
**Academic year** — 2024–2025

[See our final-year Disaster Response Drone project](https://github.com/Vikrantrm/Disaster-Response-Drone)
