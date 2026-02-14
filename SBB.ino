#include <Servo.h>

// ------------------- PIN DEFINITIONS -------------------
// BTS7960 (Flywheel motor)
#define BTS_RPWM 10
#define BTS_LPWM 11
#define BTS_R_EN 7
#define BTS_L_EN 8

// L298N (DC motor)
#define MOTOR_ENA 3   // PWM
#define MOTOR_IN1 5
#define MOTOR_IN2 6

// Servo
#define SERVO_PIN 9

// ------------------- OBJECTS -------------------
Servo steeringServo;

// ------------------- TIMING VARIABLES -------------------
// BTS7960 timing
unsigned long btsPrevMillis = 0;
const unsigned long btsIntervalForward = 4000; // 3 seconds forward
const unsigned long btsIntervalStop = 3000;    // 2 seconds stop
const unsigned long btsIntervalReverse = 4000; // 3 seconds reverse
int btsState = 0; // 0: forward, 1: stop, 2: reverse

// L298N timing
unsigned long l298nPrevMillis = 0;
const unsigned long l298nInterval = 1000; // 1 seconds on, 1 seconds off
int l298nState = 0; // 0: on, 1: off

// Servo timing
unsigned long servoPrevMillis = 0;
const unsigned long servoInterval = 2000; // 2 seconds for each movement
int servoState = 0; // 0: center, 1: right, 2: left

// ------------------- SETUP -------------------
void setup() {
  // BTS7960 setup
  pinMode(BTS_RPWM, OUTPUT);
  pinMode(BTS_LPWM, OUTPUT);
  pinMode(BTS_R_EN, OUTPUT);
  pinMode(BTS_L_EN, OUTPUT);
  digitalWrite(BTS_R_EN, HIGH);
  digitalWrite(BTS_L_EN, HIGH);

  // L298N setup
  pinMode(MOTOR_ENA, OUTPUT);
  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);

  // Servo setup
  steeringServo.attach(SERVO_PIN);
  steeringServo.write(90); // start at center

  // Set initial states
  btsForward(100);
  l298nStop();
  steeringServo.write(90);
}

// ------------------- MOTOR FUNCTIONS -------------------
void btsForward(int speedPWM) {
  analogWrite(BTS_RPWM, speedPWM);
  analogWrite(BTS_LPWM, 0);
}

void btsReverse(int speedPWM) {
  analogWrite(BTS_RPWM, 0);
  analogWrite(BTS_LPWM, speedPWM);
}

void btsStop() {
  analogWrite(BTS_RPWM, 0);
  analogWrite(BTS_LPWM, 0);
}

void l298nForward(int speedPWM) {
  digitalWrite(MOTOR_IN1, HIGH);
  digitalWrite(MOTOR_IN2, LOW);
  analogWrite(MOTOR_ENA, speedPWM);
}

void l298nStop() {
  digitalWrite(MOTOR_IN1, LOW);
  digitalWrite(MOTOR_IN2, LOW);
  analogWrite(MOTOR_ENA, 0);
}

// ------------------- MAIN LOOP -------------------
void loop() {
  unsigned long currentMillis = millis();

  // ----- BTS7960 Control -----
  if (btsState == 0 && currentMillis - btsPrevMillis >= btsIntervalForward) {
    btsPrevMillis = currentMillis;
    btsStop();
    btsState = 1;
  } else if (btsState == 1 && currentMillis - btsPrevMillis >= btsIntervalStop) {
    btsPrevMillis = currentMillis;
    btsReverse(100);
    btsState = 2;
  } else if (btsState == 2 && currentMillis - btsPrevMillis >= btsIntervalReverse) {
    btsPrevMillis = currentMillis;
    btsForward(100);
    btsState = 0;
  }

  // ----- L298N Control -----
  if (l298nState == 0 && currentMillis - l298nPrevMillis >= l298nInterval) {
    l298nPrevMillis = currentMillis;
    l298nStop();
    l298nState = 1;
  } else if (l298nState == 1 && currentMillis - l298nPrevMillis >= l298nInterval) {
    l298nPrevMillis = currentMillis;
    l298nForward(100);
    l298nState = 0;
  }
  
  // ----- Servo Control -----
  if (currentMillis - servoPrevMillis >= servoInterval) {
    servoPrevMillis = currentMillis;
    switch (servoState) {
      case 0:
        steeringServo.write(50); // Turn left
        servoState = 1;
        break;
      case 1:
        steeringServo.write(110); // Turn right
        servoState = 2;
        break;
      case 2:
        steeringServo.write(90); // Center
        servoState = 0;
        break;
    }
  }
}