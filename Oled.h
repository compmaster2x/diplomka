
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
    enum class Screen : uint8_t {
        MainMenu,
        MotionMenu,
        MainItem,
        DeviceItem
    };

    Adafruit_SSD1306 _display;

    Screen _currentScreen;

    uint8_t _selectedMainItem;
    uint8_t _selectedMotionItem;

    bool _displayEnabled;

    void drawCurrentScreen();

    void drawMenuList(
        const char* title,
        const char* const items[],
        uint8_t itemCount,
        uint8_t selectedItem
    );

    void drawMainItem();
    void drawDeviceItem();
};
