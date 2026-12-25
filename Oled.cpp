
#include "Oled.h"
#include <Wire.h>

namespace {
    constexpr uint8_t SCREEN_WIDTH = 128;
    constexpr uint8_t SCREEN_HEIGHT = 64;
    constexpr uint8_t OLED_ADDRESS = 0x3C;

    const char* const mainMenuItems[] = {
        "Motion Settings",
        "Sonar Settings",
        "Settings",
        "Monitoring"
    };

    const char* const motionMenuItems[] = {
        "Servo 1",
        "Servo 2",
        "Servo 3",
        "Motor"
    };

    constexpr uint8_t MAIN_MENU_ITEM_COUNT = 4;
    constexpr uint8_t MOTION_MENU_ITEM_COUNT = 4;
}

OledMenu::OledMenu()
    : _display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1),
      _currentScreen(Screen::MainMenu),
      _selectedMainItem(0),
      _selectedMotionItem(0),
      _displayEnabled(true) {
}

bool OledMenu::begin() {
    Wire.begin();

    if (!_display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
        return false;
    }

    drawCurrentScreen();

    return true;
}

void OledMenu::drawCurrentScreen() {
    switch (_currentScreen) {
        case Screen::MainMenu:
            drawMenuList(
                "MANIPULATOR MENU",
                mainMenuItems,
                MAIN_MENU_ITEM_COUNT,
                _selectedMainItem
            );
            break;

        case Screen::MotionMenu:
            drawMenuList(
                "MOTION SETTINGS",
                motionMenuItems,
                MOTION_MENU_ITEM_COUNT,
                _selectedMotionItem
            );
            break;

        case Screen::MainItem:
            drawMainItem();
            break;

        case Screen::DeviceItem:
            drawDeviceItem();
            break;
    }
}

void OledMenu::drawMenuList(
    const char* title,
    const char* const items[],
    uint8_t itemCount,
    uint8_t selectedItem
) {
    _display.clearDisplay();

    _display.setTextSize(1);
    _display.setTextColor(SSD1306_WHITE);

    _display.setCursor(0, 0);
    _display.println(title);

    _display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

    for (uint8_t i = 0; i < itemCount; i++) {
        uint8_t y = 14 + i * 11;

        if (i == selectedItem) {
            _display.fillRect(0, y - 1, 128, 9, SSD1306_WHITE);
            _display.setTextColor(SSD1306_BLACK);
        } else {
            _display.setTextColor(SSD1306_WHITE);
        }

        _display.setCursor(2, y);
        _display.println(items[i]);
    }

    _display.display();
}

void OledMenu::drawMainItem() {
    _display.clearDisplay();

    _display.setTextSize(1);
    _display.setTextColor(SSD1306_WHITE);

    _display.setCursor(0, 0);
    _display.println("Selected item:");

    _display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

    _display.setCursor(0, 25);
    _display.println(mainMenuItems[_selectedMainItem]);

    _display.setCursor(0, 52);
    _display.println("BACK: MENU");

    _display.display();
}

void OledMenu::drawDeviceItem() {
    _display.clearDisplay();

    _display.setTextSize(1);
    _display.setTextColor(SSD1306_WHITE);

    _display.setCursor(0, 0);
    _display.println("Motion Settings");

    _display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

    _display.setCursor(0, 25);
    _display.println(motionMenuItems[_selectedMotionItem]);

    _display.setCursor(0, 52);
    _display.println("BACK: PREVIOUS");

    _display.display();
}

void OledMenu::toggleDisplay() {
    _displayEnabled = !_displayEnabled;

    if (_displayEnabled) {
        _display.ssd1306_command(SSD1306_DISPLAYON);
        drawCurrentScreen();
    } else {
        _display.ssd1306_command(SSD1306_DISPLAYOFF);
    }
}

void OledMenu::moveSelectionDown() {
    if (_currentScreen == Screen::MainMenu) {
        _selectedMainItem++;

        if (_selectedMainItem >= MAIN_MENU_ITEM_COUNT) {
            _selectedMainItem = 0;
        }

        drawCurrentScreen();
    }
    else if (_currentScreen == Screen::MotionMenu) {
        _selectedMotionItem++;

        if (_selectedMotionItem >= MOTION_MENU_ITEM_COUNT) {
            _selectedMotionItem = 0;
        }

        drawCurrentScreen();
    }
}

void OledMenu::moveSelectionUp() {
    if (_currentScreen == Screen::MainMenu) {
        if (_selectedMainItem == 0) {
            _selectedMainItem = MAIN_MENU_ITEM_COUNT - 1;
        } else {
            _selectedMainItem--;
        }

        drawCurrentScreen();
    }
    else if (_currentScreen == Screen::MotionMenu) {
        if (_selectedMotionItem == 0) {
            _selectedMotionItem = MOTION_MENU_ITEM_COUNT - 1;
        } else {
            _selectedMotionItem--;
        }

        drawCurrentScreen();
    }
}

void OledMenu::selectItem() {
    switch (_currentScreen) {
        case Screen::MainMenu:
            if (_selectedMainItem == 0) {
                _currentScreen = Screen::MotionMenu;
            } else {
                _currentScreen = Screen::MainItem;
            }
            break;

        case Screen::MotionMenu:
            _currentScreen = Screen::DeviceItem;
            break;

        default:
            return;
    }

    drawCurrentScreen();
}

void OledMenu::goBack() {
    switch (_currentScreen) {
        case Screen::MotionMenu:
        case Screen::MainItem:
            _currentScreen = Screen::MainMenu;
            break;

        case Screen::DeviceItem:
            _currentScreen = Screen::MotionMenu;
            break;

        case Screen::MainMenu:
            return;
    }

    drawCurrentScreen();
}
