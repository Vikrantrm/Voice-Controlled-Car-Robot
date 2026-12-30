// Voice-Controlled Robot Car | January 2025
// Vikrant R M, Sudharshanan S and Niranjan Balaji V A
//
// Arduino Uno + AFMotor-compatible V1 motor shield, channels M1 to M4.
// Adapted from Code.txt with the original timing and command mapping.
// Send one complete frame at 9600 baud with no line ending, e.g. *stop#.
// The names of the routines describe the original code. Check motor
// orientation and polarity on your own chassis before driving.
// The blocking delays below must finish before the next command is read.

#include <AFMotor.h>

String command;

AF_DCMotor motor1(1, MOTOR12_1KHZ);
AF_DCMotor motor2(2, MOTOR12_1KHZ);
AF_DCMotor motor3(3, MOTOR34_1KHZ);
AF_DCMotor motor4(4, MOTOR34_1KHZ);

void forward();
void backward();
void right();
void left();
void Stop();

void setup() {
  Serial.begin(9600);
}

void loop() {
  delay(10);
  while (Serial.available()) {
    command = "";
    command = Serial.readString();
  }
  Serial.print(command);

  // Keep these assignments in sync with the original car's Code.txt.
  if (command == "*turn right#") {
    forward();
  } else if (command == "*turn left#") {
    backward();
  } else if (command == "*move backward#") {
    left();
  } else if (command == "*move forward#") {
    right();
  } else if (command == "*stop#") {
    Stop();
  }
  command = "";
}

void forward() {
  motor1.setSpeed(255);
  motor1.run(FORWARD);
  motor2.setSpeed(255);
  motor2.run(FORWARD);
  motor3.setSpeed(255);
  motor3.run(FORWARD);
  motor4.setSpeed(255);
  motor4.run(FORWARD);
  delay(1500);
  Stop();
}

void backward() {
  motor1.setSpeed(255);
  motor1.run(BACKWARD);
  motor2.setSpeed(255);
  motor2.run(BACKWARD);
  motor3.setSpeed(255);
  motor3.run(BACKWARD);
  motor4.setSpeed(255);
  motor4.run(BACKWARD);
  delay(1500);
  Stop();
}

void right() {
  motor1.setSpeed(255);
  motor1.run(FORWARD);
  motor2.setSpeed(255);
  motor2.run(FORWARD);
  motor3.setSpeed(255);
  motor3.run(BACKWARD);
  motor4.setSpeed(255);
  motor4.run(BACKWARD);
  delay(500);
  Stop();
}

void left() {
  motor1.setSpeed(255);
  motor1.run(BACKWARD);
  motor2.setSpeed(255);
  motor2.run(BACKWARD);
  motor3.setSpeed(255);
  motor3.run(FORWARD);
  motor4.setSpeed(255);
  motor4.run(FORWARD);
  delay(500);
  Stop();
}

void Stop() {
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  motor3.run(RELEASE);
  motor4.run(RELEASE);
}
