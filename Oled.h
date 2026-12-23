#pragma once

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

class OledMenu {
public:
    OledMenu();

    bool begin();

private:
    Adafruit_SSD1306 _display;
    uint8_t _selectedItem;

    void drawMenu();
};