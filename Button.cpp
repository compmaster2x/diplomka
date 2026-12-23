#include "Button.h"

Button::Button(uint8_t pin)
    : _pin(pin),
      _lastReading(HIGH),
      _buttonState(HIGH),
      _lastDebounceTime(0) {
}

void Button::begin() {
    pinMode(_pin, INPUT_PULLUP);

    _lastReading = digitalRead(_pin);
    _buttonState = _lastReading;
}

bool Button::wasPressed() {
    bool reading = digitalRead(_pin);

    if (reading != _lastReading) {
        _lastDebounceTime = millis();
        _lastReading = reading;
    }

    if (millis() - _lastDebounceTime >= DEBOUNCE_DELAY) {
        if (reading != _buttonState) {
            _buttonState = reading;

            if (_buttonState == LOW) {
                return true;
            }
        }
    }

    return false;
}