
#include "JoystickServo.h"

namespace {
    constexpr int JOYSTICK_DEAD_ZONE_MIN = 492;
    constexpr int JOYSTICK_DEAD_ZONE_MAX = 532;

    constexpr float MAX_SPEED = 60.0;

    constexpr int MIN_ANGLE = 1;
    constexpr int MAX_ANGLE = 179;
}

JoystickServo::JoystickServo(int joystickPin, int servoPin)
    : _joystickPin(joystickPin),
      _servoPin(servoPin),
      _currentAngle(90.0),
      _lastUpdateTime(0) {
}

void JoystickServo::begin() {
    _servo.attach(_servoPin);
    _servo.write(90);
    _lastUpdateTime = millis();
}

void JoystickServo::update() {
    unsigned long currentTime = millis();
    unsigned long elapsedTime = currentTime - _lastUpdateTime;

    _lastUpdateTime = currentTime;

    // Ограничиваем временной интервал, чтобы избежать резких скачков.
    if (elapsedTime > 50) {
        elapsedTime = 50;
    }

    int joystickValue = analogRead(_joystickPin);

    float speed = 0;
    int direction = 0;

    if (joystickValue < JOYSTICK_DEAD_ZONE_MIN) {
        direction = -1;

        speed = (float)(JOYSTICK_DEAD_ZONE_MIN - joystickValue)
                / JOYSTICK_DEAD_ZONE_MIN * MAX_SPEED;
    }
    else if (joystickValue > JOYSTICK_DEAD_ZONE_MAX) {
        direction = 1;

        speed = (float)(joystickValue - JOYSTICK_DEAD_ZONE_MAX)
                / (1023 - JOYSTICK_DEAD_ZONE_MAX) * MAX_SPEED;
    }

    float movement = speed * elapsedTime / 1000.0;

    _currentAngle += direction * movement;

    _currentAngle = constrain(_currentAngle, MIN_ANGLE, MAX_ANGLE);

    _servo.write((int)_currentAngle);
    Serial.println(joystickValue);
}
