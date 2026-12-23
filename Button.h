#pragma once

#include <Arduino.h>

class Button {
public:
    Button(uint8_t pin);

    void begin();
    bool wasPressed();

private:
    uint8_t _pin;

    bool _lastReading;
    bool _buttonState;

    unsigned long _lastDebounceTime;
    static constexpr unsigned long DEBOUNCE_DELAY = 50;
};