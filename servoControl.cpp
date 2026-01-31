#include "servoControl.h"
#include <Servo.h>
#include <Arduino.h>

Servo servo;

SERVOCONTROL::SERVOCONTROL() {}
SERVOCONTROL::~SERVOCONTROL() {}

void SERVOCONTROL::initServo() {
  servo.attach(pin);
  servo.write(90); // closed
}

void SERVOCONTROL::enabledServo(bool enabled, float weight) {

  // START dispensing
  if (enabled && !dispensing) {
    dispensing = true;
    servo.write(180); // open
  }

  // KEEP OPEN until weight reaches 50g
  if (dispensing) {
    if (weight >= 50.0) {
      servo.write(90); // close
      dispensing = false;
    }
  }
}
