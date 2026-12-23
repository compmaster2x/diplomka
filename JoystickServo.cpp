
#include "JoystickServo.h"

JoystickServo::JoystickServo(int joystickPin, int servoPin) {
    _joystickPin = joystickPin;
    _servoPin = servoPin;
}

void JoystickServo::begin() {
    _servo.attach(_servoPin);
    _servo.write(90);
}

void JoystickServo::update() {
    int x = analogRead(_joystickPin);

    Serial.println(x);

    int angle = map(x, 0, 1023, 0, 180);

    _servo.write(angle);
}
