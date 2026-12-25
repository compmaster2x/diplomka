
#ifndef JOYSTICK_SERVO_H
#define JOYSTICK_SERVO_H

#include <Arduino.h>
#include <Servo.h>

class JoystickServo {
public:
    JoystickServo(int joystickPin, int servoPin);

    void begin();
    void update();

private:
    int _joystickPin;
    int _servoPin;

    Servo _servo;

    float _currentAngle;
    unsigned long _lastUpdateTime;
};

#endif
