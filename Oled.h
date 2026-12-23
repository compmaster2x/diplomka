#pragma once

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

class OledMenu {
public:
    OledMenu();
    void toggleDisplay();
    void moveSelectionDown();
    void moveSelectionUp();
    void selectItem();
    void goBack();
    bool begin();

private:
    Adafruit_SSD1306 _display;
    uint8_t _selectedItem;
    bool _itemScreenOpen;

    void drawSelectedItem();
    void drawMenu();
};