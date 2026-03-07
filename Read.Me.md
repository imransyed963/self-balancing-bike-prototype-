# Arduino Multi-Motor Control System



## Overview:

### This project demonstrates non-blocking control of

A flywheel DC motor using BTS7960

A DC motor using L298N

A servo motor for steering

All components run simultaneously using millis() timing (no delay()), which is mandatory if you’re serious about robotics or control systems.

This is not a balancing algorithm. It’s a hardware test + timing control framework.

##### 

##### Hardware Used

Arduino (UNO / Nano / compatible)

BTS7960 motor driver (Flywheel)

L298N motor driver (DC motor)

Servo motor (steering)

DC motors

External power supply (mandatory for motors)

Pin Configuration

BTS7960 (Flywheel Motor)

Signal

Arduino Pin

RPWM

10

LPWM

11

R\_EN

7

L\_EN

8

L298N (DC Motor)

Signal

Arduino Pin

ENA (PWM)

3

IN1

5

IN2

6

Servo

Signal

Arduino Pin

Signal

9



##### Functional Behavior

BTS7960 Flywheel Motor

Runs in a repeating cycle:

Forward for 4 seconds

Stop for 3 seconds

Reverse for 4 seconds

PWM speed: 100 (out of 255)

**Purpose:**

Verify direction control

Stress-test driver switching

Validate enable pins

L298N DC Motor

Simple toggle logic:

ON for 1 second

OFF for 1 second

Repeats continuously

PWM speed: 100

**Purpose:**

Confirm PWM control

Confirm direction pins logic

Servo Motor (Steering)

Moves in a 3-state loop every 2 seconds:

Center → 90°

Left → 50°

Right → 110°

**Purpose:**

Check servo range

Verify independent timing

Timing Strategy (Important)

This project does NOT use delay().

**Instead:**

millis() is used for each subsystem independently

Motors and servo do not block each other

This structure is required for future upgrades like:

PID control

IMU feedback

Bluetooth control

Self-balancing logic

If you don’t understand this, stop here and learn millis() properly.

How to Run

Connect all hardware correctly (double-check grounds)

Power motors from an external supply

Upload the sketch



##### Observe:

Flywheel changing direction

DC motor toggling ON/OFF

Servo sweeping left/right/center

Safety Notes

Never power motors from Arduino 5V

Use common GND between Arduino and drivers

Secure the flywheel mechanically before testing

Start with low PWM values

Known Limitations

No feedback control (open loop)

No sensors used

No acceleration ramping

No fault detection

This is intentional. This code is a foundation, not a final robot.

Next Logical Upgrades (Don’t Skip Order)

Add IMU (MPU6050)

Implement angle estimation (Complementary / Kalman)

Replace timing logic with control loops

Add PID

Integrate Bluetooth / Serial commands

If you jump straight to PID without mastering this, you’ll fail. Period.

NOTE: coding and basic circuit diagrams is done with AI (chatGPT,GEMINI,CLAUDIA).


