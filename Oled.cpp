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
      _selectedItem(0),
      _itemScreenOpen(false) {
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

void OledMenu::toggleDisplay() {
    static bool displayEnabled = true;

    displayEnabled = !displayEnabled;

    if (displayEnabled) {
        _display.ssd1306_command(SSD1306_DISPLAYON);
        drawMenu();
    } else {
        _display.ssd1306_command(SSD1306_DISPLAYOFF);
    }
}

void OledMenu::moveSelectionDown() {
    if (_itemScreenOpen) {
        return;
    }

    _selectedItem++;

    if (_selectedItem >= MENU_ITEM_COUNT) {
        _selectedItem = 0;
    }

    drawMenu();
}

void OledMenu::moveSelectionUp() {
    if (_itemScreenOpen) {
        return;
    }

    if (_selectedItem == 0) {
        _selectedItem = MENU_ITEM_COUNT - 1;
    } else {
        _selectedItem--;
    }

    drawMenu();
}

void OledMenu::selectItem() {
    if (_itemScreenOpen) {
        return;
    }

    _itemScreenOpen = true;
    drawSelectedItem();
}

void OledMenu::drawSelectedItem() {
    _display.clearDisplay();

    _display.setTextSize(1);
    _display.setTextColor(SSD1306_WHITE);

    _display.setCursor(0, 0);
    _display.println("Selected item:");

    _display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

    _display.setCursor(0, 25);
    _display.println(menuItems[_selectedItem]);

    _display.setCursor(0, 52);
    _display.println("SELECT: BACK");

    _display.display();
}

void OledMenu::goBack() {
    if (!_itemScreenOpen) {
        return;
    }

    _itemScreenOpen = false;
    drawMenu();
}