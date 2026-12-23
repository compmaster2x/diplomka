#include "Oled.h"
#include <Wire.h>

namespace {
    constexpr uint8_t SCREEN_WIDTH = 128;
    constexpr uint8_t SCREEN_HEIGHT = 64;
    constexpr uint8_t OLED_ADDRESS = 0x3C;

    const char* menuItems[] = {
        "Servo Settings",
        "Stepper Settings",
        "Sonar Settings",
        "Signal Settings",
        "Reset Settings",
        "Monitoring"
    };

    constexpr uint8_t MENU_ITEM_COUNT = 6;
}

OledMenu::OledMenu()
    : _display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1),
      _selectedItem(0) {
}

bool OledMenu::begin() {
    Wire.begin();

    if (!_display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
        return false;
    }

    drawMenu();

    return true;
}

void OledMenu::drawMenu() {
    _display.clearDisplay();

    _display.setTextSize(1);
    _display.setTextColor(SSD1306_WHITE);

    _display.setCursor(0, 0);
    _display.println("MANIPULATOR MENU");

    _display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

    for (uint8_t i = 0; i < MENU_ITEM_COUNT; i++) {
        uint8_t y = 13 + i * 8;

        if (i == _selectedItem) {
            _display.fillRect(0, y - 1, 128, 8, SSD1306_WHITE);
            _display.setTextColor(SSD1306_BLACK);
        } else {
            _display.setTextColor(SSD1306_WHITE);
        }

        _display.setCursor(2, y);
        _display.println(menuItems[i]);
    }

    _display.display();
}