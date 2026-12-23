#include "JoystickServo.h"
#include "Oled.h"
#include "Button.h"

JoystickServo controller(A0, 9);

OledMenu oledMenu;
Button displayButton(2);
Button downButton(3);
Button upButton(4);
Button selectButton(5);

void setup() {
  Serial.begin(115200);
  downButton.begin();
  controller.begin();
  upButton.begin();
  selectButton.begin();
  if (!oledMenu.begin()) {
    Serial.println("OLED initialization failed!");
  }

  displayButton.begin();
}

void loop() {
  controller.update();

  if (displayButton.wasPressed()) {
    oledMenu.toggleDisplay();
  }

  if (downButton.wasPressed()) {
    oledMenu.moveSelectionDown();
  }

  if (upButton.wasPressed()) {
    oledMenu.moveSelectionUp();
  }

  if (selectButton.wasPressed()) {
    oledMenu.selectItem();
  }
}